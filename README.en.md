# ESP32 remote-controlled car

[Português](README.md) · [Firmware](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) · [Schematic](docs/montagem.md#esquema-original) · [Parts](docs/lista-de-materiais.md) · [Tests](tests/controle.cpp)

I built this car during my electronics course so I could drive it from my phone. The ESP32 receives commands from a web browser over Wi-Fi or from a Bluetooth app and drives the motors through an H-bridge.

## Steering and automatic stop

The first channel to send a direction takes control. Either channel can stop the car, even if the other one started the movement.

If the ESP32 goes **500 ms** without a new movement command, the firmware switches off all four control outputs.

![Forward commands at 0, 120 and 240 ms. The stop threshold falls at 740 ms.](assets/timeout.svg)

_The last command arrives at 240 ms and expires at 740 ms. The time the wheels take to stop depends on the hardware._

## Technical documentation

The C++ firmware compiled for ESP32 and passed software tests for control handoff, disconnection and stopping.

<details>
<summary>Commands and H-bridge signals</summary>

| Command | `F` | `B` | `L` | `R` | `S` |
| --- | --- | --- | --- | --- | --- |
| Action | Forward | Reverse | Left | Right | Stop |

The [signal table](docs/montagem.md#comandos) lists the level of each GPIO. The [Controle class](firmware/wifi-bluetooth/Controle.h) determines which channel can change direction.

![Original circuit diagram with the ESP32 and H-bridge](images/diagramas/esquema-original.png)

</details>

<details>
<summary>Assembly, build and setup</summary>

> Check the markings on the H-bridge and its power supply before powering up. Disconnect the motors while testing the logic signals.

1. Use an ESP32 board with Bluetooth Classic SPP. Copy [the sketch](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) and [Controle.h](firmware/wifi-bluetooth/Controle.h) into a folder named `carrinho_wifi_bluetooth`.
2. Open the sketch in Arduino IDE and set a local Wi-Fi password. The [reference build](docs/montagem.md#compilação-e-teste-de-lógica) uses a 4 MB ESP32 Dev Module, Arduino-ESP32 2.0.17 and **Minimal SPIFFS**. The default application partition was too small. Check flash capacity and back up your data before changing the partition layout.
3. Verify the build. With the firmware on the board, open the serial monitor at 115200 baud and test each interface separately.

**Wi-Fi** · Connect to `Carrinho_ESP32` and open the address shown in the serial monitor. Hold a direction to move. Releasing the button or leaving the tab requests a stop. If the command expires, release and press again.

**Bluetooth Classic** · Pair with `Carrinho_ESP32_RC`. Configure the SPP client to repeat the direction while the button is held, for example every 150 ms, and send `S` on release.

See the [Wi-Fi and Bluetooth coexistence guide](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/coexist.html).

</details>

<details>
<summary>C++ controller tests</summary>

From the repository root, run the tests with a C++11 compiler.

```sh
g++ -std=c++11 tests/controle.cpp -o controle
./controle
```

Expect `Controle OK`. The tests also cover invalid commands and timer rollover. See the [bench procedure](docs/montagem.md#roteiro-de-bancada) to check the physical outputs.

</details>

[Credits](docs/creditos.md) · [References](docs/referencias.md)
