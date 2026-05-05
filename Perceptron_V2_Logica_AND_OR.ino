// =====================================================
// PERCEPTRON SIMPLE PARA LOGICAS AND Y OR EN ARDUINO
// 2 botones como entradas
// LED externo en pin 13
// Entradas bipolares: 1 y -1
// =====================================================

// ---------------- PINES ----------------
const int Btn_1 = 2;
const int Btn_2 = 3;
const int LED_13 = 13;

// ---------------- VARIABLES DE BOTONES ----------------
int estado_Btn_1 = 0;
int estado_Btn_2 = 0;

// ---------------- PARAMETROS DEL PERCEPTRON ----------------
const float alpha = 0.4;   // Tasa de aprendizaje
const int x0 = 1;          // Bias fijo

// ---------------- TABLAS DE ENTRENAMIENTO ----------------
// Formato bipolar:
// x0, x1, x2
int entradas[4][3] = {
  {1,  1,  1},
  {1,  1, -1},
  {1, -1,  1},
  {1, -1, -1}
};

// Salidas deseadas
// AND:  1, -1, -1, -1
int yd_AND[4] = { 1, -1, -1, -1 };

// OR:   1,  1,  1, -1
int yd_OR[4]  = { 1,  1,  1, -1 };

// ---------------- PESOS INICIALES ----------------
// Puedes usar estos valores del pizarrón/profesor
float w0_AND = 0.64;
float w1_AND = 0.37;
float w2_AND = 0.33;

float w0_OR = -0.30;
float w1_OR = 0.70;
float w2_OR = 0.80;

// ---------------- CONTROL DE IMPRESION ----------------
unsigned long ultimoTiempo = 0;
const unsigned long intervalo = 500;

// =====================================================
// FUNCION DE ACTIVACION
// =====================================================
int activacion(float suma) {
  if (suma >= 0) {
    return 1;
  } else {
    return -1;
  }
}

// =====================================================
// CALCULAR SALIDA DEL PERCEPTRON
// y = x0*w0 + x1*w1 + x2*w2
// =====================================================
int calcularSalida(int x0, int x1, int x2, float w0, float w1, float w2, float &suma) {
  suma = (x0 * w0) + (x1 * w1) + (x2 * w2);
  return activacion(suma);
}

// =====================================================
// ENTRENAR PERCEPTRON
// =====================================================
void entrenarPerceptron(float &w0, float &w1, float &w2, int yd[4], const char *nombreLogica) {
  bool aprendido = false;
  int epoca = 0;
  const int maxEpocas = 100;

  Serial.println("====================================");
  Serial.print("ENTRENANDO LOGICA: ");
  Serial.println(nombreLogica);
  Serial.println("====================================");

  while (!aprendido && epoca < maxEpocas) {
    aprendido = true;
    epoca++;

    Serial.print("Epoca: ");
    Serial.println(epoca);

    for (int i = 0; i < 4; i++) {
      int xi0 = entradas[i][0];
      int xi1 = entradas[i][1];
      int xi2 = entradas[i][2];

      float suma = 0.0;
      int y = calcularSalida(xi0, xi1, xi2, w0, w1, w2, suma);

      int error = yd[i] - y;

      Serial.print("Fila ");
      Serial.print(i + 1);
      Serial.print(" -> x0=");
      Serial.print(xi0);
      Serial.print(" x1=");
      Serial.print(xi1);
      Serial.print(" x2=");
      Serial.print(xi2);
      Serial.print(" | suma=");
      Serial.print(suma, 4);
      Serial.print(" | y=");
      Serial.print(y);
      Serial.print(" | yd=");
      Serial.print(yd[i]);
      Serial.print(" | error=");
      Serial.println(error);

      if (error != 0) {
        w0 = w0 + (alpha * error * xi0);
        w1 = w1 + (alpha * error * xi1);
        w2 = w2 + (alpha * error * xi2);

        aprendido = false;

        Serial.println("  Ajustando pesos...");
        Serial.print("  Nuevo w0 = ");
        Serial.println(w0, 6);
        Serial.print("  Nuevo w1 = ");
        Serial.println(w1, 6);
        Serial.print("  Nuevo w2 = ");
        Serial.println(w2, 6);
      }
    }

    Serial.println("------------------------------------");
  }

  Serial.print("ENTRENAMIENTO TERMINADO PARA ");
  Serial.println(nombreLogica);
  Serial.print("Epocas usadas: ");
  Serial.println(epoca);

  Serial.print("Pesos finales -> w0=");
  Serial.print(w0, 6);
  Serial.print(" w1=");
  Serial.print(w1, 6);
  Serial.print(" w2=");
  Serial.println(w2, 6);

  Serial.println();
}

// =====================================================
// LEER BOTONES Y CONVERTIR A ENTRADAS BIPOLARES
// LOW  = presionado = 1
// HIGH = no presionado = -1
// =====================================================
void leerEntradasBipolares(int &x1, int &x2) {
  estado_Btn_1 = digitalRead(Btn_1);
  estado_Btn_2 = digitalRead(Btn_2);

  if (estado_Btn_1 == LOW) {
    x1 = 1;
  } else {
    x1 = -1;
  }

  if (estado_Btn_2 == LOW) {
    x2 = 1;
  } else {
    x2 = -1;
  }
}

// =====================================================
// SETUP
// =====================================================
void setup() {
  pinMode(Btn_1, INPUT_PULLUP);
  pinMode(Btn_2, INPUT_PULLUP);
  pinMode(LED_13, OUTPUT);

  digitalWrite(LED_13, LOW);

  Serial.begin(9600);
  delay(1000);

  Serial.println("=== RED NEURONAL SIMPLE - PERCEPTRON AND / OR ===");
  Serial.println("Boton presionado = 1");
  Serial.println("Boton no presionado = -1");
  Serial.println();

  // Entrenamiento de ambas logicas
  entrenarPerceptron(w0_AND, w1_AND, w2_AND, yd_AND, "AND");
  entrenarPerceptron(w0_OR,  w1_OR,  w2_OR,  yd_OR,  "OR");
}

// =====================================================
// LOOP
// =====================================================
void loop() {
  if (millis() - ultimoTiempo >= intervalo) {
    ultimoTiempo = millis();

    int x1, x2;
    leerEntradasBipolares(x1, x2);

    float sumaAND = 0.0;
    float sumaOR  = 0.0;

    int yAND = calcularSalida(x0, x1, x2, w0_AND, w1_AND, w2_AND, sumaAND);
    int yOR  = calcularSalida(x0, x1, x2, w0_OR,  w1_OR,  w2_OR,  sumaOR);

    //ENCENDIDO DE LED
    if (yAND == 1) {
      digitalWrite(LED_13, HIGH);
    } else {
      digitalWrite(LED_13, LOW);
    }

    Serial.println("====================================");
    Serial.print("Entradas -> x1=");
    Serial.print(x1);
    Serial.print(" x2=");
    Serial.println(x2);

    Serial.print("AND -> suma=");
    Serial.print(sumaAND, 4);
    Serial.print(" | salida=");
    Serial.println(yAND);

    Serial.print("OR  -> suma=");
    Serial.print(sumaOR, 4);
    Serial.print(" | salida=");
    Serial.println(yOR);

    Serial.println("Tabla rapida:");
    Serial.println("x1 x2 | AND OR");
    Serial.print(x1);
    Serial.print("  ");
    Serial.print(x2);
    Serial.print("  |  ");
    Serial.print(yAND);
    Serial.print("   ");
    Serial.println(yOR);
  }
}