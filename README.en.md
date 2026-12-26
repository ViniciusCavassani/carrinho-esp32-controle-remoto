# ESP32 remote-controlled car

[Português](README.md) · [Firmware](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) · [Schematic and signal table](docs/montagem.md) · [Parts](docs/lista-de-materiais.md)

I built this car as an electronics course project. Its current sketch combines a local web page and Bluetooth Classic serial control. Both paths feed one motor command handler.

> The combined sketch still needs compilation and hardware checks. The controller has no automatic stop on connection loss. Keep the motors disconnected when checking logic outputs.

![Original school project schematic](images/diagramas/esquema-original.png)

## Controller checks

1. Confirm that the ESP32 board supports Bluetooth Classic SPP. Open the sketch in the Arduino IDE, allowing it to create a folder named `carrinho_wifi_bluetooth` locally if prompted. Set your own access point password in the local copy.
2. Record board and core version. Verify the sketch and use the serial monitor at 115200 baud.
3. Connect to `Carrinho_ESP32` and open the address printed by the board. For Bluetooth, pair with `Carrinho_ESP32_RC` using an SPP client.
4. Check the two inputs separately. The commands are `F` forward, `B` reverse, `L` left, `R` right and `S` stop. Compare IN1 through IN4 on GPIOs 19, 18, 5 and 4 with the [signal table](docs/montagem.md#comandos).

The last processed command controls the outputs. A successful web request does not confirm motor motion.

## Open hardware questions

The drawing labels U1 as L398M. The parts list mentions mini L298N, and older project notes mention L298M. Check the actual module and power distribution before connecting the motor stage. [Track the verification](https://github.com/ViniciusCavassani/carrinho-esp32-controle-remoto/issues/1).

[Credits](docs/creditos.md) · [References](docs/referencias.md)
