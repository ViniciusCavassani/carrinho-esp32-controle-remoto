# Lista de materiais

Inventário do projeto escolar. As divergências entre o desenho e a lista de materiais estão anotadas para conferência na montagem física.

| Componente | Quantidade | Especificação registrada |
|---|---:|---|
| Placa ESP32 | 1 | Modelo exato não indicado. |
| Ponte H dupla mini | 1 | A lista menciona mini L298N. O desenho traz L398M em U1. Confira a inscrição da peça antes de usar a pinagem. |
| Kit de carrinho robótico | 1 | Kit com chassi e motores. Modelo não indicado. |
| LED verde de 5 mm | 2 | — |
| LED vermelho de 5 mm | 2 | — |
| Diodo de sinal 1N4148 | 4 | — |
| Resistor | 4 | O desenho mostra 470 Ω. A documentação indica 1/8 W e uma lista ilustrada traz “479R”. Confira o valor no componente. |
| Conector fêmea de 2 pinos, 2,54 mm, 180° | 5 | — |
| Conector fêmea de 5 pinos, 2,54 mm, 180° | 2 | — |
| Conector fêmea de 10 pinos, 2,54 mm, 180° | 2 | — |
| Barra de pinos macho 1×40, 11,2 mm, 180° | 1 | — |
| Borne azul de 2 pinos KF-3000/KRE 2 | 2 | — |
| Cabo flexível vermelho e preto | 0,5 m de cada cor | Seção registrada: 0,25 mm². |
| Chave liga/desliga MTS101, 2 terminais | 1 | Especificação registrada: 6 A, 125–250 V. |
| Bateria Ni-MH | 1 | 6 V, 2700 mAh, conector JST-BEC. |

## Notas

- Os registros anteriores também mencionam L298M. Confira a inscrição da placa e do circuito integrado antes de escolher a documentação técnica. Veja o [desenho original](montagem.md#esquema-original).
- As referências R1 a R4 aparecem como `470R` na imagem original.
- Os documentos incluem LEDs e diodos, mas o firmware publicado não os aciona como funções do controle remoto.
