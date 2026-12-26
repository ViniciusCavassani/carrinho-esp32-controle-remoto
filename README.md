<h1 align="center">Carrinho de controle remoto com ESP32</h1>

<p align="center">🟢 <strong>Projeto concluído</strong></p>

Construí este carrinho no curso de Eletrônica para transformar o celular em um controle remoto. O ESP32 recebe os comandos por Wi-Fi ou Bluetooth e controla os motores por meio de uma ponte H.

<p align="center"><code>ESP32</code> &nbsp; <code>C++</code> &nbsp; <code>Wi-Fi</code> &nbsp; <code>Bluetooth SPP</code></p>

<p align="center"><a href="README.en.md">English</a> &nbsp;·&nbsp; <a href="firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino">Firmware</a> &nbsp;·&nbsp; <a href="docs/montagem.md">Esquema</a> &nbsp;·&nbsp; <a href="docs/lista-de-materiais.md">Materiais</a></p>

## Funcionalidades

- **Controle pelo navegador.** O ESP32 cria uma rede local. Basta segurar o botão de direção na página e soltar para pedir a parada.
- **Controle por Bluetooth.** Um aplicativo com suporte a Bluetooth Classic SPP envia as mesmas cinco instruções.
- **Parada automática.** O primeiro canal ativo escolhe a direção. Ambos podem parar o carrinho, e o firmware desativa as saídas se ficar 500 ms sem um novo comando válido.

## Demonstração dos comandos

| Comando | `F` | `B` | `L` | `R` | `S` |
| --- | --- | --- | --- | --- | --- |
| Ação | Frente | Ré | Esquerda | Direita | Parar |

![Exemplo de F em 0, 120 e 240 ms. Sem nova direção, o limite de parada chega em 740 ms.](assets/timeout.svg)

No exemplo, o último comando de avanço chega aos 240 ms. Sem renovação, o limite para solicitar a parada chega aos 740 ms. O gráfico representa a lógica do controlador, sem medir a frenagem das rodas.

## Resultados e aprendizados

O firmware com Wi-Fi e Bluetooth compilou para ESP32 e passou nos testes de software de troca de canal, desconexão e parada. Aprendi a definir qual controle pode mudar a direção e a garantir que ambos possam pedir a parada.

## Documentação técnica

> **Montagem.** Confira a identificação da ponte H e a alimentação do módulo antes de ligar o circuito. Verifique os sinais com os motores desconectados.

<details>
<summary>Configurar a placa e os controles</summary>

1. Confira as [identificações do esquema](docs/montagem.md#esquema-original). Consulte o módulo físico para identificar as ligações de alimentação.
2. Use um ESP32 com Bluetooth Classic SPP. Copie [o sketch](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) e [Controle.h](firmware/wifi-bluetooth/Controle.h) para a mesma pasta local chamada `carrinho_wifi_bluetooth`. Abra o arquivo `.ino` na Arduino IDE.
3. Configure uma senha própria na cópia local. A compilação de referência usa ESP32 Dev Module de 4 MB com **Minimal SPIFFS**. Use **Verificar** na IDE. Confira o [ambiente de compilação](docs/montagem.md#compilação-e-teste-de-lógica) antes de gravar. A partição padrão testada foi pequena demais. Confira a capacidade da flash e faça backup dos dados antes de mudar as partições.
4. Com os motores desconectados, abra o Monitor Serial em 115200 baud. Teste cada interface separadamente com a [tabela de sinais](docs/montagem.md#comandos).

| Controle | Como acessar |
| --- | --- |
| Wi-Fi | Conecte-se à rede local `Carrinho_ESP32`. Abra o endereço exibido no Monitor Serial. O roteador doméstico não participa. |
| Bluetooth Classic | Pareie com `Carrinho_ESP32_RC`. Em um cliente SPP, associe os botões a `F`, `B`, `L`, `R` e `S`. |

- **Página local** — segure uma direção com o mouse, o dedo ou as teclas Espaço ou Enter. Soltar, sair da aba ou perder o foco solicita parada. Se o movimento expirar, solte e pressione de novo.
- **Bluetooth** — configure o aplicativo para repetir a letra da direção enquanto o botão estiver pressionado, por exemplo a cada 150 ms, e enviar `S` ao soltar. Um único envio gera apenas um pulso de movimento.

A [documentação de coexistência](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/coexist.html) descreve restrições para Wi-Fi e Bluetooth simultâneos.

</details>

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

<details>
<summary>Executar os testes de controle em C++</summary>

Na raiz do projeto, com um compilador C++11, execute o teste da [lógica de controle](firmware/wifi-bluetooth/Controle.h).

```sh
g++ -std=c++11 tests/controle.cpp -o controle
./controle
```

A saída esperada é `Controle OK`. O teste verifica troca de canal, parada, perda de conexão e a virada do contador de tempo.

</details>

[Tabela de sinais](docs/montagem.md#comandos) · [Lógica de controle](firmware/wifi-bluetooth/Controle.h) · [Autoria e créditos](docs/creditos.md) · [Referências](docs/referencias.md)
