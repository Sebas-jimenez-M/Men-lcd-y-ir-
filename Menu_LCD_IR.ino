#include <LiquidCrystal_I2C.h>
#include <IRremote.h> 
const int IR_PIN = 11;
const int BUZZER_PIN = 9;

// --- Configuración del LCD ---
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- Configuración IR V2 ---
IRrecv irrecv(IR_PIN);   // Crea el objeto receptor
decode_results results;  // Crea un objeto de resultados

// --- Códigos del Control Remoto (del PDF) ---
#define IR_UP     0xFFE21D // "CH+"
#define IR_DOWN   0xFFA25D  // "CH-"
#define IR_SELECT 0xFF629D  // "CH"
#define IR_BACK   0xFF22DD  // "<<"
#define IR_REPEAT 0xFFFFFFFF  // Código de repetición estándar

// --- Definiciones del Menú ---
String mainMenu[] = {
  "Menu 1: LEDs",
  "Menu 2: Sensor",
  "Menu 3: Status"
};
const int MAIN_MENU_SIZE = sizeof(mainMenu) / sizeof(mainMenu[0]);

String subMenu1[] = {
  "Accion: LED On",
  "Accion: LED Off"
};
const int SUB_MENU_1_SIZE = sizeof(subMenu1) / sizeof(subMenu1[0]);


// --- Variables de Estado del Menú ---
int menuState = 0;
int menuIndex = 0;

// --- Prototipos de Funciones ---
void handleIR(unsigned long code);
void beep();
void navigateMenu(int direction);
void selectMenu();
void backMenu();
void displayMenu();


// ------------------------------------
//     FUNCIÓN DE CONFIGURACIÓN
// ------------------------------------
void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  irrecv.enableIRIn(); // Iniciar el receptor
  Serial.println("Receptor IR Iniciado (Sintaxis V2)...");
  displayMenu();
}


// ------------------------------------
//      BUCLE PRINCIPAL
// ------------------------------------
void loop() {
  if (irrecv.decode(&results)) {
    Serial.print("Codigo IR: 0x");
    Serial.println(results.value, HEX);
    handleIR(results.value);
    irrecv.resume();
  }
}


// ------------------------------------
//      DEFINICIONES DE FUNCIONES
// ------------------------------------

/**
 * Maneja la lógica para un código IR recibido.
 */
void handleIR(unsigned long code) {
  if (code == IR_REPEAT) {
    return;
  }
  switch (code) {
    case IR_UP:
      navigateMenu(-1); break;
    case IR_DOWN:
      navigateMenu(1);  break;
    case IR_SELECT:
      selectMenu();     break;
    case IR_BACK:
      backMenu();       break;
  }
}

void beep() {
  // Genera un tono manualmente
  // Esto crea un tono de ~1500 Hz durante 75ms
  for (long i = 0; i < 75; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delayMicroseconds(333); // 1,000,000 / 1500 Hz / 2 (ciclo de trabajo)
    digitalWrite(BUZZER_PIN, LOW);
    delayMicroseconds(333);
  }
}

void navigateMenu(int direction) {
  beep(); // Pitido al navegar

  int menuSize = 0;
  if (menuState == 0) {
    menuSize = MAIN_MENU_SIZE;
  } else if (menuState == 1) {
    menuSize = SUB_MENU_1_SIZE;
  }

  menuIndex = menuIndex + direction;

  if (menuIndex < 0) {
    menuIndex = menuSize - 1;
  } else if (menuIndex >= menuSize) {
    menuIndex = 0;
  }
  displayMenu();
}

/**
 * Maneja la pulsación del botón "Select".
 */
void selectMenu() {
  beep(); // Pitido al seleccionar

  if (menuState == 0) { // Menú Principal
    if (menuIndex == 0) {
      menuState = 1;
      menuIndex = 0;
    } else if (menuIndex == 1) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Lectura Sensor");
      delay(1000);
    } else if (menuIndex == 2) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Sistema OK");
      delay(1000);
    }
  }

  else if (menuState == 1) { // Submenú 1
    if (menuIndex == 0) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("LED Encendido");
      delay(1000);
    } else if (menuIndex == 1) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("LED Apagado");
      delay(1000);
    }
  }
  displayMenu();
}

/**
 * Maneja la pulsación del botón "Back".
 */
void backMenu() {
  beep();
  if (menuState > 0) {
    menuState = 0;
    menuIndex = 0;
  }
  displayMenu();
}

/**
 * Dibuja el estado actual del menú en el LCD.
 */
void displayMenu() {
  lcd.clear();
  String line1, line2;

  if (menuState == 0) { // Menú Principal
    line1 = "> " + mainMenu[menuIndex];
    if (menuIndex + 1 < MAIN_MENU_SIZE) {
      line2 = "  " + mainMenu[menuIndex + 1];
    }
  }

  else if (menuState == 1) { // Submenú 1
    line1 = "> " + subMenu1[menuIndex];
    if (menuIndex + 1 < SUB_MENU_1_SIZE) {
      line2 = "  " + subMenu1[menuIndex + 1];
    }
  }

  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}