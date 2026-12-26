#include <Arduino.h>
#include <esp_timer.h>
#include "Controle.h"
#include <WiFi.h>
#include <WebServer.h>
#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error "Bluetooth Classic não está habilitado neste alvo."
#endif

#if !defined(CONFIG_BT_SPP_ENABLED)
#error "Bluetooth Serial (SPP) não está disponível neste alvo."
#endif

// Credenciais demonstrativas do ponto de acesso criado pelo ESP32.
// Troque a senha antes de usar o carrinho.
const char* WIFI_SSID = "Carrinho_ESP32";
const char* WIFI_PASSWORD = "carrinho123";
const char* BLUETOOTH_NAME = "Carrinho_ESP32_RC";

// GPIOs documentados no esquema enviado e no código original.
const uint8_t IN1 = 19;
const uint8_t IN2 = 18;
const uint8_t IN3 = 5;
const uint8_t IN4 = 4;

WebServer server(80);
BluetoothSerial SerialBT;

void moverFrente() {
  // Mantém a combinação do firmware recebido.
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void moverTras() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void parar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void girarEsquerda() {
  // Motor A avança e motor B recua, conforme a orientação descrita no código original.
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void girarDireita() {
  // Motor A recua e motor B avança, conforme a orientação descrita no código original.
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

Controle controle;
portMUX_TYPE trava = portMUX_INITIALIZER_UNLOCKED;
esp_timer_handle_t vigia = nullptr;
bool bluetoothPronto = false;

// Executado na tarefa do esp_timer, mesmo se o servidor HTTP estiver esperando.
void vigiarMotores(void*) {
  portENTER_CRITICAL(&trava);
  if (controle.expirar(millis())) parar();
  portEXIT_CRITICAL(&trava);
}

void desconectar(Canal canal) {
  portENTER_CRITICAL(&trava);
  if (controle.desconectar(canal)) parar();
  portEXIT_CRITICAL(&trava);
}

Resposta processarComando(char comando, Canal origem, bool renovar = false) {
  portENTER_CRITICAL(&trava);
  const char anterior = controle.comando;
  Resposta resultado = controle.receber(comando, origem, millis(), renovar);
  if (controle.comando != anterior) {
    parar();
    switch (controle.comando) {
      case 'F': moverFrente(); break;
      case 'B': moverTras(); break;
      case 'L': girarEsquerda(); break;
      case 'R': girarDireita(); break;
    }
  }
  portEXIT_CRITICAL(&trava);
  return resultado;
}

void handleRoot() {
  const char pagina[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="pt-BR">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Carrinho ESP32</title>
  <style>
    body { font-family: sans-serif; text-align: center; margin: 2rem auto; max-width: 32rem; }
    .grid { display: grid; grid-template-columns: repeat(3, 1fr); gap: .7rem; }
    button { touch-action: none; user-select: none; min-height: 4rem; font-size: 1.1rem; }
    .stop { background: #b42318; color: white; }
  </style>
</head>
<body>
  <h1>Carrinho ESP32</h1>
  <p>Segure uma direção para mover. Solte para parar.</p>
  <div class="grid">
    <span></span><button data-move="F">Frente</button><span></span>
    <button data-move="L">Girar à esquerda</button>
    <button class="stop">Parar</button>
    <button data-move="R">Girar à direita</button>
    <span></span><button data-move="B">Ré</button><span></span>
  </div>
  <p id="status" aria-live="polite">Parado</p>
  <script>
    const estado = document.getElementById('status');
    let gesto = null;

    async function enviar(valor, renovar = false) {
      const cancelamento = new AbortController();
      const limite = setTimeout(() => cancelamento.abort(), 350);
      try {
        const resposta = await fetch('/cmd?value=' + valor + (renovar ? '&renovar=1' : ''), {
          method: 'POST', cache: 'no-store', signal: cancelamento.signal
        });
        if (resposta.status === 409) throw new Error('Outro controle está ativo.');
        if (resposta.status === 410) throw new Error('Movimento encerrado.');
        if (!resposta.ok) throw new Error('Comando recusado.');
      } finally {
        clearTimeout(limite);
      }
    }

    function parar(forcar = false) {
      if (!gesto && !forcar) return;
      const anterior = gesto;
      gesto = null;
      if (anterior) clearTimeout(anterior.timer);
      estado.textContent = 'Parada solicitada.';
      enviar('S').catch(() => {
        if (!gesto) estado.textContent = 'Sem confirmação de parada.';
      });
    }

    async function repetir(atual) {
      try {
        await enviar(atual.valor, atual.renovar);
        atual.renovar = true;
        if (gesto !== atual) return;
        estado.textContent = 'Comando aceito: ' + atual.valor;
        atual.timer = setTimeout(() => repetir(atual), 120);
      } catch (erro) {
        if (gesto !== atual) return;
        gesto = null;
        estado.textContent = ['Outro controle está ativo.', 'Movimento encerrado.'].includes(erro.message)
          ? erro.message : 'Sem resposta. Solte e tente novamente.';
      }
    }

    function iniciar(botao, id) {
      if (gesto || document.hidden) return;
      gesto = { botao, valor: botao.dataset.move, id, renovar: false };
      repetir(gesto);
    }

    for (const botao of document.querySelectorAll('[data-move]')) {
      botao.oncontextmenu = e => e.preventDefault();
      botao.onpointerdown = e => {
        if (e.button !== 0 || !e.isPrimary) return;
        botao.setPointerCapture(e.pointerId);
        iniciar(botao, e.pointerId);
      };
      botao.onpointerup = botao.onpointercancel = botao.onlostpointercapture = e => {
        if (gesto && gesto.id === e.pointerId) parar();
      };
      botao.onkeydown = e => {
        if (e.key !== ' ' && e.key !== 'Enter') return;
        e.preventDefault();
        if (!e.repeat) iniciar(botao, e.key);
      };
      botao.onkeyup = e => { if (gesto && gesto.id === e.key) parar(); };
      botao.onblur = () => { if (gesto && gesto.botao === botao) parar(); };
    }
    document.querySelector('.stop').onclick = () => parar(true);
    window.onblur = window.onpagehide = () => parar();
    document.onvisibilitychange = () => { if (document.hidden) parar(); };
  </script>
</body>
</html>)rawliteral";
  server.send(200, "text/html; charset=utf-8", pagina);
}

void handleWebCommand() {
  const String valor = server.arg("value");
  Resposta resultado = processarComando(valor.length() == 1 ? valor[0] : '?', Canal::Web, server.hasArg("renovar"));
  server.sendHeader("Cache-Control", "no-store");
  if (resultado == Resposta::Ocupado) {
    server.send(409, "text/plain", "Outro controle ativo");
  } else if (resultado == Resposta::Expirado) {
    server.send(410, "text/plain", "Comando expirado");
  } else if (resultado == Resposta::Aceito) {
    server.send(200, "text/plain", "OK");
  } else {
    server.send(400, "text/plain", "Use F, B, L, R ou S");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  parar();

  esp_timer_create_args_t opcoes = {};
  opcoes.callback = vigiarMotores;
  opcoes.name = "parada";
  if (esp_timer_create(&opcoes, &vigia) != ESP_OK ||
      esp_timer_start_periodic(vigia, 20000) != ESP_OK) {
    Serial.println("Falha no temporizador. Controle desativado.");
    while (true) delay(1000);
  }

  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP(WIFI_SSID, WIFI_PASSWORD)) {
    Serial.println("Falha ao iniciar o ponto de acesso Wi-Fi.");
  } else {
    Serial.print("Rede Wi-Fi: ");
    Serial.println(WIFI_SSID);
    Serial.print("Abra no navegador: http://");
    Serial.println(WiFi.softAPIP());
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/cmd", HTTP_POST, handleWebCommand);
  server.on("/cmd", HTTP_GET, handleWebCommand);
  server.begin();

  bluetoothPronto = SerialBT.begin(BLUETOOTH_NAME);
  if (!bluetoothPronto) {
    Serial.println("Falha ao iniciar o Bluetooth Serial.");
  } else {
    Serial.print("Bluetooth pronto: ");
    Serial.println(BLUETOOTH_NAME);
  }
}

void loop() {
  if (!WiFi.softAPgetStationNum()) desconectar(Canal::Web);
  if (bluetoothPronto) {
    if (!SerialBT.hasClient()) {
      desconectar(Canal::Bluetooth);
      for (int i = 0; i < 64 && SerialBT.available(); ++i) SerialBT.read();
    } else {
      // Limite por ciclo para evitar que um fluxo contínuo impeça o atendimento HTTP.
      for (int i = 0; i < 32 && SerialBT.available(); ++i) {
        processarComando(static_cast<char>(SerialBT.read()), Canal::Bluetooth);
      }
    }
  }
  server.handleClient();
  delay(5);
}
