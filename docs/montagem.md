# Montagem e verificação do controlador

[Início](../README.md) · [Lista de materiais](lista-de-materiais.md) · [Firmware](../firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino)

## Esquema original

![Esquema escolar com ESP32, ponte H, LEDs e conectores](../images/diagramas/esquema-original.png)

| Registro | Identificação |
| --- | --- |
| Legenda de U1 na imagem | L398M |
| Lista ilustrada | mini L298N |
| Referências anteriores do projeto | L298M |

Para reproduzir a montagem, use a inscrição do componente físico como referência e confira a pinagem na folha de dados correspondente. O desenho também inclui LEDs e diodos. O firmware controla os quatro sinais da ponte e não oferece comandos independentes para os LEDs.

A lista registra uma bateria Ni-MH de 6 V e 2700 mAh. O desenho disponível não esclarece por completo a distribuição da alimentação entre bateria, ESP32 e driver. Confira o módulo real antes de planejar a alimentação.

## Comandos

A ordem das colunas segue o [firmware](../firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino). **1** representa nível alto e **0** representa nível baixo. O sentido físico depende da montagem.

| Caractere | Ação solicitada | IN1 · GPIO 19 | IN2 · GPIO 18 | IN3 · GPIO 5 | IN4 · GPIO 4 |
| --- | --- | ---: | ---: | ---: | ---: |
| F | Frente | 1 | 0 | 0 | 1 |
| B | Ré | 0 | 1 | 1 | 0 |
| L | Girar à esquerda | 1 | 0 | 1 | 0 |
| R | Girar à direita | 0 | 1 | 0 | 1 |
| S | Parar | 0 | 0 | 0 | 0 |

## Compilação e teste de lógica

Compilado com Arduino CLI 1.6.1, core ESP32 2.0.17, ESP32 Dev Module e flash de 4 MB. Wi-Fi e Bluetooth juntos excederam o espaço de aplicação padrão de 1.310.720 bytes. O esquema **Minimal SPIFFS** oferece 1.966.080 bytes por aplicação e permitiu compilar. Confirme a capacidade da placa e preserve os dados antes de trocar o esquema, pois os limites das partições mudam.

Em um terminal com Arduino CLI e o core instalado, use uma pasta temporária com os dois arquivos. Os comandos abaixo verificam o programa sem gravar a placa.

```sh
dir=$(mktemp -d)
mkdir "$dir/carrinho_wifi_bluetooth"
cp firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino firmware/wifi-bluetooth/Controle.h "$dir/carrinho_wifi_bluetooth/"
arduino-cli compile --fqbn esp32:esp32:esp32:PartitionScheme=min_spiffs "$dir/carrinho_wifi_bluetooth"
g++ -std=c++11 -Wall -Wextra -Werror tests/controle.cpp -o "$dir/controle"
"$dir/controle"
```

O [teste em C++](../tests/controle.cpp) usa a mesma classe do firmware. Verifica o limite de 500 ms, a renovação, o estouro de `millis()`, a desconexão, os comandos inválidos e a disputa entre canais. O navegador foi verificado com respostas HTTP simuladas. A página envia `POST /cmd?value=F` e repete após 120 ms de cada resposta, com `&renovar=1`. Uma renovação vencida recebe 410, um canal ocupado recebe 409. O controle distingue os canais Wi-Fi e Bluetooth. Use só uma página de controle por vez.

## Roteiro de bancada

A tabela descreve os níveis definidos no firmware. Os testes automatizados verificam a lógica de controle. Eles não medem a tensão nas saídas nem o tempo de frenagem das rodas. Mantenha os motores desconectados durante os testes dos sinais.

1. Registre placa, core, revisão do sketch e resultado da compilação.
2. Verifique as quatro saídas logo após a partida. O comando inicial é de parada.
3. Pela página local, compare cada comando com a tabela e retorne a `S` após cada caso.
4. Repita com Bluetooth SPP. Registre qual caractere o aplicativo enviou.
5. Interrompa o envio sem enviar `S`. Meça o intervalo entre o último comando recebido e os quatro níveis baixos. O limite lógico é de 500 ms com verificação a cada 20 ms. Meça também o caso de desconexão do cliente Bluetooth ou da última estação Wi-Fi.
6. Mantenha uma direção ativa em um canal e envie outra pelo segundo. A primeira deve se manter. Envie `S` pelo segundo e confira os quatro níveis baixos. Após parada pela página, o Bluetooth deve enviar `S` ou permanecer em silêncio por pelo menos 500 ms para retomar.
7. Confirme que a página deixa de renovar ao soltar o botão ou mudar de aba. Uma renovação atrasada após a parada deve ser recusada.

Registre interface, comando, níveis previstos, níveis observados e resultado. Antes de conectar os motores, confira a montagem e o comportamento dos sinais quando a conexão é interrompida.
