# ESP32 remote-controlled car

[Português](README.md) · [Firmware](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) · [Schematic and signal table](docs/montagem.md) · [Parts](docs/lista-de-materiais.md)

I built this car as an electronics course project. Its current sketch combines a local web page and Bluetooth Classic serial control. Both paths feed one motor command handler.

> The combined sketch compiled for ESP32 Dev Module with a 4 MB flash layout and Minimal SPIFFS. The controller passed host tests. Hardware validation is still pending. Keep the motors disconnected when checking logic outputs.

![Original school project schematic](images/diagramas/esquema-original.png)

## Controller checks

1. Confirm that the ESP32 board supports Bluetooth Classic SPP. Copy both [the sketch](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) and [Controle.h](firmware/wifi-bluetooth/Controle.h) into a local folder named `carrinho_wifi_bluetooth`. Set your own access point password locally.
2. Open the sketch in Arduino IDE. The tested build uses Arduino-ESP32 2.0.17 with **Minimal SPIFFS**. The default application partition was too small. Check flash capacity and back up data before changing the partition layout. Verify the sketch. Use 115200 baud for serial output.
3. Connect to `Carrinho_ESP32` and open the address printed by the board. For Bluetooth, pair with `Carrinho_ESP32_RC` using an SPP client.
4. Check the two inputs separately. The commands are `F` forward, `B` reverse, `L` left, `R` right and `S` stop. Compare IN1 through IN4 on GPIOs 19, 18, 5 and 4 with the [signal table](docs/montagem.md#comandos).

Hold a direction on the web page and release to request a stop. Configure the SPP client to repeat the direction while held (e.g. every 150 ms) and send `S` on release. The first channel to send a direction controls motion until a stop, loss of that connection or expiry. Either channel can stop the car. A timer checks every 20 ms for 500 ms without a valid movement command. Actual stopping time and physical movement still need to be measured.

Run the host tests from the repository root with `g++ -std=c++11 tests/controle.cpp -o controle && ./controle`.

## Open hardware questions

The drawing labels U1 as L398M. The parts list mentions mini L298N, and older project notes mention L298M. Check the actual module and power distribution before connecting the motor stage. [Track the verification](https://github.com/ViniciusCavassani/carrinho-esp32-controle-remoto/issues/1).

[Credits](docs/creditos.md) · [References](docs/referencias.md)
