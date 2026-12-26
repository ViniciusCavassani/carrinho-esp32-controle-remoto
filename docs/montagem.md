# Montagem e verificação do controlador

[Início](../README.md) · [Lista de materiais](lista-de-materiais.md) · [Firmware](../firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino)

## Esquema original

![Esquema escolar com ESP32, ponte H, LEDs e conectores](../images/diagramas/esquema-original.png)

| Registro | Identificação |
| --- | --- |
| Legenda de U1 na imagem | L398M |
| Lista ilustrada | mini L298N |
| Referências anteriores do projeto | L298M |

Ainda é preciso conferir a inscrição do componente físico. O desenho também inclui LEDs e diodos. O firmware controla os quatro sinais da ponte e não oferece comandos independentes para os LEDs.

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

## Verificação proposta

Os valores da tabela vêm da leitura do programa. A validação física segue pendente. Mantenha os motores desconectados durante os testes dos sinais.

1. Registre placa, core, revisão do sketch e resultado da compilação.
2. Verifique as quatro saídas logo após a partida. O comando inicial é de parada.
3. Pela página local, compare cada comando com a tabela e retorne a `S` após cada caso.
4. Repita com Bluetooth SPP. Registre qual caractere o aplicativo enviou.
5. Observe a perda de comunicação com os motores ainda desconectados. Não conte com uma parada automática.
6. Se avaliar os dois meios juntos, anote a ordem dos comandos no Monitor Serial. Compare os níveis medidos com a última instrução processada.

Registre interface, comando, níveis previstos, níveis observados e resultado. Deixe a validação de movimento pendente até verificar a montagem e o comportamento na perda de controle.
