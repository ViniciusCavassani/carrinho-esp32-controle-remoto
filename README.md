# Carrinho de controle remoto com ESP32

[English](README.en.md) · [Firmware](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) · [Montagem](docs/montagem.md) · [Materiais](docs/lista-de-materiais.md)

Desenvolvi este carrinho no curso técnico de Eletrônica. Uma página local e um aplicativo Bluetooth enviam os mesmos cinco comandos ao ESP32. Cada comando gera uma combinação de sinais para a ponte H.

> **Estado do projeto.** O carrinho foi construído. O firmware combinado compilou para ESP32 Dev Module com flash de 4 MB e partição Minimal SPIFFS. A lógica de parada passou em simulação. O tempo de resposta e as saídas físicas aguardam validação. Para verificar os comandos, mantenha os motores desconectados.

## Duas entradas, um controle

```mermaid
flowchart TD
    W["Página local"] -->|Wi-Fi| H["Servidor HTTP"]
    B["Aplicativo"] -->|Bluetooth Classic| S["Serial SPP"]
    H --> C["Comando de movimento"]
    S --> C
    C --> P["GPIOs 19, 18, 5 e 4"]
    P --> M["Ponte H"]
```

O primeiro canal que envia uma direção assume o controle. Para trocar de canal, envie **S** ou deixe o comando expirar. Qualquer canal pode pedir parada. Se o ESP32 ficar **500 ms sem receber uma direção aceita**, um temporizador que verifica o prazo a cada 20 ms solicita a parada. A página confirma a aceitação do comando pelo ESP32. O movimento real depende do circuito.

- **Página local** — segure uma direção com o mouse, o dedo ou as teclas Espaço ou Enter. Soltar, sair da aba ou perder o foco solicita parada. Se o movimento expirar, solte e pressione de novo.
- **Bluetooth** — configure o aplicativo para repetir a letra da direção enquanto o botão estiver pressionado, por exemplo a cada 150 ms, e enviar `S` ao soltar. Um único envio gera apenas um pulso de movimento.

## Preparar a demonstração

1. Confira o [esquema e as divergências de identificação](docs/montagem.md#esquema-original). O desenho não documenta toda a alimentação.
2. Use um ESP32 com Bluetooth Classic SPP. Copie [o sketch](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) e [Controle.h](firmware/wifi-bluetooth/Controle.h) para a mesma pasta local chamada `carrinho_wifi_bluetooth`. Abra o arquivo `.ino` na Arduino IDE.
3. Configure uma senha própria na cópia local e use **Verificar**. Confira o [ambiente de compilação](docs/montagem.md#compilação-e-teste-de-lógica) antes de gravar. A partição padrão testada foi pequena demais. Confira a capacidade da flash e faça backup dos dados antes de mudar as partições.
4. Com os motores desconectados, abra o Monitor Serial em 115200 baud. Teste cada interface separadamente com a [tabela de sinais](docs/montagem.md#comandos).

| Controle | Como acessar |
| --- | --- |
| Wi-Fi | Conecte-se à rede local `Carrinho_ESP32`. Abra o endereço exibido no Monitor Serial. O roteador doméstico não participa. |
| Bluetooth Classic | Pareie com `Carrinho_ESP32_RC`. Em um cliente SPP, associe os botões a `F`, `B`, `L`, `R` e `S`. |

O funcionamento simultâneo das duas interfaces precisa de ensaio. A [documentação de coexistência](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/coexist.html) descreve restrições para essa combinação.

## Próximos passos

- [ ] [Confirmar a ponte H e registrar os ensaios](https://github.com/ViniciusCavassani/carrinho-esp32-controle-remoto/issues/1).
- [ ] Documentar a distribuição da alimentação e a orientação real dos motores.
- [ ] Medir o tempo de parada nas saídas quando os comandos cessarem.

[Autoria e créditos](docs/creditos.md) · [Referências consultadas](docs/referencias.md)
