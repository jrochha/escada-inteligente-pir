// ============================================================
// PROJETO: ESCADA COM 6 LEDs AZUIS E SENSOR PIR (versão final)
// Autor: Prof. Thiago José da Rocha
// Explicações em português para fins didáticos
// ============================================================

// ======== CONFIGURAÇÕES GERAIS ========

// Quantidade de LEDs
const byte NUM_LEDS = 6;

// Pinos PWM conectados aos LEDs (permitem controle de brilho)
const byte ledPins[NUM_LEDS] = {3, 5, 6, 9, 10, 11};

// Pino do sensor PIR
const byte PIR_PIN = 2;

// ======== AJUSTES DE EFEITO ========

// Passo de incremento/diminuição do brilho (0 a 255)
const int FADE_STEP = 5;

// Intervalo de tempo entre cada passo de brilho (em milissegundos)
const unsigned long FADE_DELAY = 20;

// Tempo de espera entre o acendimento de um LED e o próximo (500 milisegundos)
const unsigned long LED_DELAY = 500;

// Tempo que todos os LEDs permanecem acesos antes de apagar (2500 milisegundos)
const unsigned long HOLD_TIME = 2500;

// ======== AJUSTES DO SENSOR PIR ========

// Se o PIR envia LOW quando detecta movimento, use true.
// Se ele envia HIGH (padrão da maioria dos modelos), use false.
const bool PIR_ACTIVE_LOW = false;

// Tempo mínimo que o sinal do PIR precisa ficar ativo para ser aceito
const unsigned long PIR_VALIDATE_MS = 250; // 250 ms

// Tempo de “descanso” após o ciclo, antes de permitir novo acionamento
const unsigned long PIR_COOLDOWN_MS = 4000; // 4 segundos

// Tempo que o PIR precisa para estabilizar ao ligar (evita falso acionamento)
const unsigned long PIR_STARTUP_DELAY = 6000; // 6 segundos

// ======== VARIÁVEIS DE CONTROLE ========

// Estados do sistema
enum State { IDLE, FADE_IN, HOLD, FADE_OUT, COOLDOWN };
State state = IDLE; // começa no modo repouso (IDLE)

int currentLed = 0; // LED atual sendo aceso ou apagado
int brightness = 0; // nível de brilho (0 a 255)

unsigned long tLast = 0;        // controla o tempo entre os passos do fade
unsigned long tHold = 0;        // controla o tempo de espera com LEDs acesos
unsigned long tPirEdge = 0;     // marca o momento em que o PIR foi acionado
unsigned long tCooldownEnd = 0; // define o tempo em que termina o cooldown
unsigned long startTime = 0;    // marca o momento em que o Arduino foi ligado

// ======== FUNÇÃO PARA LER O SENSOR PIR ========
bool pirReadRaw() {
  int v = digitalRead(PIR_PIN);
  return PIR_ACTIVE_LOW ? (v == LOW) : (v == HIGH);
}

// Variáveis auxiliares para controle do PIR
bool pirWasActive = false;   // estado anterior
bool pirValidActive = false; // estado validado (tempo mínimo)

// ======== CONFIGURAÇÃO INICIAL ========
void setup() {
  // Define todos os LEDs como saída e apaga todos
  for (byte i = 0; i < NUM_LEDS; i++) {
    pinMode(ledPins[i], OUTPUT);
    analogWrite(ledPins[i], 0); // começa apagado
  }

  // Define o pino do sensor PIR
  pinMode(PIR_PIN, PIR_ACTIVE_LOW ? INPUT_PULLUP : INPUT);

  // Guarda o momento em que o Arduino foi ligado
  startTime = millis();

  // Aguarda estabilização do PIR (impede falso disparo ao ligar)
  delay(PIR_STARTUP_DELAY);

  // Garante que os LEDs permaneçam apagados após o delay
  for (byte i = 0; i < NUM_LEDS; i++) analogWrite(ledPins[i], 0);

  // Estado inicial = repouso
  state = IDLE;
}

// ======== LOOP PRINCIPAL ========
void loop() {
  unsigned long now = millis(); // tempo atual

  // --- IGNORA O PIR NOS PRIMEIROS SEGUNDOS DE FUNCIONAMENTO ---
  if (now - startTime < PIR_STARTUP_DELAY) return;

  // --- LEITURA E FILTRO DO SENSOR PIR ---
  bool pirNow = pirReadRaw(); // leitura bruta do sensor

  // Detecta quando o PIR muda de inativo → ativo
  if (!pirWasActive && pirNow) tPirEdge = now;
  pirWasActive = pirNow;

  // Valida se o PIR ficou ativo por tempo suficiente
  pirValidActive = pirNow && (now - tPirEdge >= PIR_VALIDATE_MS);

  // ======== MÁQUINA DE ESTADOS ========
  switch (state) {

    // -------- ESTADO 1: REPOUSO (aguardando movimento) --------
    case IDLE:
      if (pirValidActive && now >= tCooldownEnd) {
        state = FADE_IN; // inicia o efeito fade-in
        currentLed = 0;
        brightness = 0;
        tLast = now;
      }
      break;

    // -------- ESTADO 2: FADE-IN (acendendo os LEDs) --------
    case FADE_IN:
      if (now - tLast >= FADE_DELAY) {
        tLast = now;
        brightness += FADE_STEP; // aumenta o brilho
        if (brightness > 255) brightness = 255;
        analogWrite(ledPins[currentLed], brightness);

        // Quando o LED atual atinge o brilho máximo...
        if (brightness == 255) {
          if (currentLed < NUM_LEDS - 1) {
            currentLed++;     // passa para o próximo LED
            brightness = 0;   // reinicia o brilho
            delay(LED_DELAY); // espera 2 segundos entre LEDs
          } else {
            state = HOLD; // todos acesos → aguarda
            tHold = now;
          }
        }
      }
      break;

    // -------- ESTADO 3: HOLD (mantém todos os LEDs acesos) --------
    case HOLD:
      if (now - tHold >= HOLD_TIME) {
        state = FADE_OUT;          // começa o apagamento
        currentLed = NUM_LEDS - 1; // começa do último LED
        brightness = 255;
        tLast = now;
      }
      break;

    // -------- ESTADO 4: FADE-OUT (apagando os LEDs) --------
    case FADE_OUT:
      if (now - tLast >= FADE_DELAY) {
        tLast = now;
        brightness -= FADE_STEP; // reduz o brilho
        if (brightness < 0) brightness = 0;
        analogWrite(ledPins[currentLed], brightness);

        // Quando o LED apaga completamente...
        if (brightness == 0) {
          if (currentLed > 0) {
            currentLed--;     // volta um LED
            brightness = 255; // reinicia brilho para o próximo
            delay(LED_DELAY); // intervalo entre apagamentos
          } else {
            // Todos apagados → entra no modo cooldown
            tCooldownEnd = now + PIR_COOLDOWN_MS;
            state = COOLDOWN;
          }
        }
      }
      break;

    // -------- ESTADO 5: COOLDOWN (aguarda antes de aceitar novo acionamento) --------
    case COOLDOWN:
      // Retorna ao estado de repouso somente quando o PIR estiver inativo
      if (now >= tCooldownEnd && !pirReadRaw()) {
        state = IDLE;
      }
      break;
  }
}
