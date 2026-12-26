<h1 align="center">ESP32 remote-controlled car</h1>

<p align="center">🟢 <strong>Completed project</strong></p>

I built this car during my electronics course to turn a phone into a remote control. The ESP32 receives commands over Wi-Fi or Bluetooth and drives the motors through an H-bridge.

<p align="center"><code>ESP32</code> &nbsp; <code>C++</code> &nbsp; <code>Wi-Fi</code> &nbsp; <code>Bluetooth SPP</code></p>

<p align="center"><a href="README.md">Português</a> &nbsp;·&nbsp; <a href="firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino">Firmware</a> &nbsp;·&nbsp; <a href="docs/montagem.md">Schematic</a> &nbsp;·&nbsp; <a href="docs/lista-de-materiais.md">Parts</a></p>

## Features

- **Web control.** The ESP32 creates a local network. Hold a direction on the page to move and release it to request a stop.
- **Bluetooth control.** A Bluetooth Classic SPP app sends the same five commands.
- **Automatic stop.** The first active channel controls direction. Either channel can stop the car, and the firmware switches the outputs off after 500 ms without a valid command.

## Command example

| Command | `F` | `B` | `L` | `R` | `S` |
| --- | --- | --- | --- | --- | --- |
| Action | Forward | Reverse | Left | Right | Stop |

![Last forward command at 240 ms. The stop threshold is reached at 740 ms.](assets/timeout.svg)

The last forward command arrives at 240 ms. With no renewal, the stop threshold falls at 740 ms. The graph illustrates controller timing. It does not measure wheel braking time.

## Results and lessons

I assembled the car during my course. The dual-interface firmware compiled for ESP32 and passed software tests for handoff, disconnection and stop behavior. I learned to coordinate two command sources by letting only one select the direction at a time.

## Technical documentation

> **Hardware.** Check the actual H-bridge and its supply before powering the circuit. Disconnect the motors when checking logic signals.

<details>
<summary>Set up the board and both controls</summary>

1. Confirm that the ESP32 board supports Bluetooth Classic SPP. Copy both [the sketch](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) and [Controle.h](firmware/wifi-bluetooth/Controle.h) into a local folder named `carrinho_wifi_bluetooth`. Set your own access point password locally.
2. Open the sketch in Arduino IDE. The tested build uses Arduino-ESP32 2.0.17 with **Minimal SPIFFS**. The default application partition was too small. Check flash capacity and back up data before changing the partition layout. Verify the sketch. Use 115200 baud for serial output.
3. Connect to `Carrinho_ESP32` and open the address printed by the board. For Bluetooth, pair with `Carrinho_ESP32_RC` using an SPP client.
4. Check the two inputs separately. The commands are `F` forward, `B` reverse, `L` left, `R` right and `S` stop. Compare IN1 through IN4 on GPIOs 19, 18, 5 and 4 with the [signal table](docs/montagem.md#comandos).

Hold a direction on the web page and release to request a stop. Configure the SPP client to repeat the direction while held (e.g. every 150 ms) and send `S` on release. The first channel to send a direction controls motion until a stop, loss of that connection or expiry. Either channel can stop the car. A timer checks every 20 ms for 500 ms without a valid movement command.

</details>

<details>
<summary>View the original project schematic</summary>

![Original school project schematic](images/diagramas/esquema-original.png)

</details>

<details>
<summary>Run the C++ controller tests</summary>

From the repository root, run the [controller](firmware/wifi-bluetooth/Controle.h) tests with a C++11 compiler.

```sh
g++ -std=c++11 tests/controle.cpp -o controle
./controle
```

Expect `Controle OK`. The tests cover control handoff, stopping, disconnects and timer rollover.

</details>

[Signal table](docs/montagem.md#comandos) · [Controller logic](firmware/wifi-bluetooth/Controle.h) · [Credits](docs/creditos.md) · [References](docs/referencias.md)
