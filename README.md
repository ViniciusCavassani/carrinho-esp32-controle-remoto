# Carrinho de controle remoto com ESP32

[English](README.en.md) · [Firmware](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) · [Esquema](docs/montagem.md#esquema-original) · [Materiais](docs/lista-de-materiais.md) · [Testes](tests/controle.cpp)

Construí este carrinho no curso de Eletrônica para controlá-lo pelo celular. O ESP32 recebe comandos pelo navegador via Wi-Fi ou por um aplicativo Bluetooth e aciona os motores por meio de uma ponte H.

## Controle e parada automática

O primeiro canal a enviar uma direção assume o controle. Por exemplo, se o carrinho avançar por um comando do navegador, o aplicativo Bluetooth pode pará-lo, mas não pode fazê-lo virar.

Se o ESP32 passar **500 ms** sem receber um novo comando de movimento, o firmware desativa as quatro saídas de controle.

![Comandos de avanço aos 0, 120 e 240 ms. O limite para a parada chega aos 740 ms.](assets/timeout.svg)

_O último comando chega aos 240 ms e expira aos 740 ms. O gráfico representa a lógica do firmware, sem medir a frenagem das rodas._

## Documentação técnica

O firmware em C++ compilou para ESP32 e passou nos testes de troca de canal, desconexão e parada.

<details>
<summary>Comandos e sinais da ponte H</summary>

| Comando | `F` | `B` | `L` | `R` | `S` |
| --- | --- | --- | --- | --- | --- |
| Ação | Frente | Ré | Esquerda | Direita | Parar |

A [tabela de sinais](docs/montagem.md#comandos) mostra os níveis de cada GPIO. A classe [Controle](firmware/wifi-bluetooth/Controle.h) define qual canal pode mudar a direção.

```mermaid
flowchart TD
    W["Página local"] -->|Wi-Fi| H["Servidor HTTP"]
    B["Aplicativo"] -->|Bluetooth Classic| S["Serial SPP"]
    H --> C["Comando de movimento"]
    S --> C
    C --> P["GPIOs 19, 18, 5 e 4"]
    P --> M["Ponte H"]
```

</details>

<details>
<summary>Montagem, compilação e configuração</summary>

> Confira a identificação da ponte H e a alimentação do módulo antes de ligar o circuito. Mantenha os motores desconectados durante os testes dos sinais.

1. Use uma placa ESP32 com Bluetooth Classic SPP. Copie o [sketch](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) e o arquivo [Controle.h](firmware/wifi-bluetooth/Controle.h) para uma pasta chamada `carrinho_wifi_bluetooth`.
2. Abra o sketch na Arduino IDE e defina uma senha para a rede local. O [ambiente de referência](docs/montagem.md#compilação-e-teste-de-lógica) usa ESP32 Dev Module de 4 MB, Arduino-ESP32 2.0.17 e **Minimal SPIFFS**. O programa excedeu o espaço da partição padrão. Confira a capacidade da memória e faça backup antes de alterar as partições.
3. Verifique a compilação. Com o firmware na placa, abra o Monitor Serial em 115200 baud e teste cada interface separadamente.

**Wi-Fi** · Conecte o celular a `Carrinho_ESP32` e abra no navegador o endereço exibido no Monitor Serial. Mantenha uma direção pressionada para mover o carrinho. Soltar o botão ou sair da aba solicita a parada. Se o comando expirar, solte o botão e pressione de novo.

**Bluetooth Classic** · Pareie o celular com `Carrinho_ESP32_RC`. Configure o aplicativo SPP para repetir a direção enquanto o botão estiver pressionado, por exemplo a cada 150 ms, e enviar `S` ao soltar.

Consulte as [restrições de uso simultâneo de Wi-Fi e Bluetooth](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/coexist.html).

</details>

<details>
<summary>Testes de controle em C++</summary>

Na raiz do repositório, execute os testes com um compilador C++11.

```sh
g++ -std=c++11 tests/controle.cpp -o controle
./controle
```

A saída esperada é `Controle OK`. Os testes cobrem também comandos inválidos e a virada do contador de tempo. Para verificar as saídas físicas, consulte o [roteiro de bancada](docs/montagem.md#roteiro-de-bancada).

</details>

[Autoria e créditos](docs/creditos.md) · [Referências](docs/referencias.md)
