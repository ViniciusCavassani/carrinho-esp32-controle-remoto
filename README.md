# Carrinho de controle remoto com ESP32

[English](README.en.md) · [Firmware](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) · [Montagem](docs/montagem.md) · [Materiais](docs/lista-de-materiais.md)

Desenvolvi este carrinho no curso técnico de Eletrônica. Uma página local e um aplicativo Bluetooth enviam os mesmos cinco comandos ao ESP32. Cada comando gera uma combinação de sinais para a ponte H.

> **Estado do projeto.** O carrinho foi construído. A compilação e o funcionamento do firmware combinado ainda precisam de validação. A perda de conexão não provoca parada automática. Para verificar os comandos, mantenha os motores desconectados.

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

A última instrução processada determina as saídas. Não há prioridade entre os controles. A mensagem da página indica o envio do comando. A confirmação de movimento exige observação independente.

## Preparar a demonstração

1. Confira o [esquema e as divergências de identificação](docs/montagem.md#esquema-original). O desenho não documenta toda a alimentação.
2. Use uma placa com suporte a Bluetooth Classic SPP. Instale o core ESP32 na Arduino IDE. Abra o [sketch](firmware/wifi-bluetooth/carrinho_wifi_bluetooth.ino) em uma cópia local. Se a IDE solicitar, aceite criar a pasta `carrinho_wifi_bluetooth` para o arquivo de mesmo nome.
3. Configure uma senha própria na cópia local antes de ativar o ponto de acesso. Selecione placa e porta, verifique a compilação e registre a versão do core.
4. Com os motores desconectados, abra o Monitor Serial em 115200 baud. Teste cada interface separadamente com a [tabela de sinais](docs/montagem.md#comandos).

| Controle | Como acessar |
| --- | --- |
| Wi-Fi | Conecte-se à rede local `Carrinho_ESP32`. Abra o endereço exibido no Monitor Serial. O roteador doméstico não participa. |
| Bluetooth Classic | Pareie com `Carrinho_ESP32_RC`. Em um cliente SPP, associe os botões a `F`, `B`, `L`, `R` e `S`. |

O funcionamento simultâneo das duas interfaces precisa de ensaio. A [documentação de coexistência](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/coexist.html) descreve restrições para essa combinação.

## Próximos passos

- [ ] [Confirmar a ponte H e registrar os ensaios](https://github.com/ViniciusCavassani/carrinho-esp32-controle-remoto/issues/1).
- [ ] Documentar a distribuição da alimentação e a orientação real dos motores.
- [ ] Avaliar uma parada automática por perda de comandos antes de testar o carrinho em movimento.

[Autoria e créditos](docs/creditos.md) · [Referências consultadas](docs/referencias.md)
