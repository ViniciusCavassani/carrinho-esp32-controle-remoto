<h1 align="center">Carrinho com ESP32</h1>

<p align="center">Um único controle de movimento recebe comandos da página local e do Bluetooth.</p>

<p align="center"><a href="README.en.md">English</a> &nbsp;·&nbsp; <a href="firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino">Firmware</a> &nbsp;·&nbsp; <a href="docs/montagem.md">Sinais e montagem</a> &nbsp;·&nbsp; <a href="docs/lista-de-materiais.md">Materiais</a> &nbsp;·&nbsp; <a href="tests/controle.cpp">Teste</a></p>

<p align="center"><code>ESP32</code> &nbsp; <code>C++</code> &nbsp; <code>Wi-Fi</code> &nbsp; <code>Bluetooth SPP</code></p>

Construí o carrinho no curso de Eletrônica. Ao juntar os dois controles, precisei resolver duas situações. Quem escolhe a direção quando há dois comandos? E o que acontece se o controle para de responder?

## Testar sem a placa

Na raiz do projeto, com um compilador C++11, execute o teste da [lógica de controle](firmware/wifi-bluetooth/Controle.h).

```sh
g++ -std=c++11 tests/controle.cpp -o controle
./controle
```

A saída esperada é `Controle OK`. O teste verifica troca de canal, parada, perda de conexão e a virada do contador de tempo.

## Quando o comando expira

Com `F` aceito em 0, 120 e 240 ms, o limite de 500 ms sem renovação chega em 740 ms. O temporizador confere o prazo a cada 20 ms. O desenho mostra o limite lógico. O tempo até as rodas pararem ainda precisa ser medido.

![Exemplo de F em 0, 120 e 240 ms. Sem nova direção, o limite de parada chega em 740 ms.](assets/timeout.svg)

| Comando | `F` | `B` | `L` | `R` | `S` |
| --- | --- | --- | --- | --- | --- |
| Ação | Frente | Ré | Esquerda | Direita | Parar |

O primeiro canal que envia uma direção assume o controle. Para trocar de canal, envie **S** ou deixe o comando expirar. Qualquer canal pode pedir parada. A página confirma a aceitação do comando pelo ESP32. O movimento real depende do circuito.

- **Página local** — segure uma direção com o mouse, o dedo ou as teclas Espaço ou Enter. Soltar, sair da aba ou perder o foco solicita parada. Se o movimento expirar, solte e pressione de novo.
- **Bluetooth** — configure o aplicativo para repetir a letra da direção enquanto o botão estiver pressionado, por exemplo a cada 150 ms, e enviar `S` ao soltar. Um único envio gera apenas um pulso de movimento.

<details>
<summary>Ver o fluxo dos comandos até a ponte H</summary>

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

## Preparar a demonstração

> **Estado do projeto.** O carrinho foi construído. O firmware combinado compilou para ESP32 Dev Module com flash de 4 MB e partição Minimal SPIFFS. A lógica de parada passou em simulação. O tempo de resposta e as saídas físicas aguardam validação. Para verificar os comandos, mantenha os motores desconectados.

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

---

<p align="center"><a href="https://github.com/ViniciusCavassani">Vinicius Cavassani</a> &nbsp;·&nbsp; <a href="https://github.com/ViniciusCavassani/esp32-led-control">Dois botões e um LED</a> &nbsp;·&nbsp; <a href="https://github.com/ViniciusCavassani/carrinho-esp32-controle-remoto/issues/new">Abrir issue</a></p>
