# Escada Inteligente com Sensor PIR

Escada com seis LEDs que acendem degrau por degrau, com efeito *fade*, quando alguém se aproxima. Depois de alguns segundos, apagam na ordem inversa.

Projeto de robótica educacional, com o código todo comentado em português para uso em sala de aula.

## Como funciona

O sistema é uma **máquina de estados** com cinco etapas:

1. **Repouso:** aguarda movimento no sensor PIR.
2. **Acendimento:** os LEDs acendem um a um, com brilho crescente.
3. **Espera:** todos ficam acesos por 2,5 segundos.
4. **Apagamento:** os LEDs apagam do último para o primeiro.
5. **Descanso:** um intervalo de 4 segundos evita disparos repetidos antes de voltar ao repouso.

## Cuidados com o sensor PIR

- **Estabilização ao ligar:** o código ignora o sensor nos primeiros 6 segundos, tempo que o PIR leva para estabilizar.
- **Validação do sinal:** o movimento só é aceito se o sinal ficar ativo por pelo menos 250 ms, o que filtra disparos falsos.
- **Configurável:** funciona com sensores que ativam em nível alto ou baixo (`PIR_ACTIVE_LOW`).

## Componentes e ligações

| Componente | Pino |
| --- | --- |
| Sensor de movimento PIR | D2 |
| 6 LEDs azuis (PWM) | D3, D5, D6, D9, D10, D11 |

Placa: Arduino Uno. Não usa bibliotecas externas.

## Ajustes

Velocidade do fade (`FADE_STEP`, `FADE_DELAY`), intervalo entre degraus (`LED_DELAY`) e tempo aceso (`HOLD_TIME`) ficam no início do código.

## Autor

Thiago José da Rocha · [LinkedIn](https://www.linkedin.com/in/thiago-rocha-14a917125)
