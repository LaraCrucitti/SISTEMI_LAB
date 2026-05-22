#include <LiquidCrystal.h>
#include <Servo.h>


const int trigPin  = 53;  //pin ultrasuoni 1
const int echoPin  = 52;  //pin ultrasuoni 2
const int buzzpin  = 31;  //pin buzz
const int led      = 26;  //pin led 

LiquidCrystal lcd(7, 6, 5, 4, 3, 2); //pin LCD
//pin bottoni 
const int p1 = 8;
const int p2 = 9;
const int p3 = 10;

Servo servo2; //creo l'oggetto servo 
const int servoPin2 = 12; //pin servo

String passwordCorretta = "12313"; //password corretta 
String passwordInserita = "";    // contenitore per la password inserita dall'utente 
int contatore = 0;
const int MASSIMO = 5;    //numero massimo di caratteri 


bool accessoConsentito = false;
int tentativiErrati = 0;  //numero di tentativi fatti 
const int MAX_TENTATIVI = 3; //massimo di tentativi 
bool sistemaBloccato = false;

void setup() {
  Serial.begin(9600);
//specifichiamo pin input output 
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzpin, OUTPUT);
  pinMode(led,     OUTPUT);

  pinMode(p1, INPUT_PULLUP);
  pinMode(p2, INPUT_PULLUP);
  pinMode(p3, INPUT_PULLUP);

  servo2.attach(servoPin2); 
  servo2.write(0);  //inizializziamo l'angolo del servo a 0 

  lcd.begin(16, 2);
  resettaSistema();
}

void loop() {
  if (sistemaBloccato) {
    // Suona buzzer continuo e blocca tutto
    tone(buzzpin, 500);  
    digitalWrite(led, HIGH);    // si accende il led 
    return; // non esegue nient'altro
  }
  if (contatore < MASSIMO) {

    if (digitalRead(p1) == LOW) { //se premo il primo pulsante 
      lcd.print("1");  //scrive 1 sul display
      passwordInserita += "1";    //aggiunge  1 alla variabile passwordInserita 
      contatore++;
      while (digitalRead(p1) == LOW);
      delay(50);
    }

    if (digitalRead(p2) == LOW) {   //se premo il secondo pulsante 
      lcd.print("2");      //scrive 2 sul display
      passwordInserita += "2";     //aggiunge  2 alla variabile passwordInserita 
      contatore++;
      while (digitalRead(p2) == LOW);
      delay(50);
    }

    if (digitalRead(p3) == LOW) {    //se premo il secondo pulsante 
      lcd.print("3");            //scrive 3 sul display
      passwordInserita += "3";     //aggiunge  3 alla variabile passwordInserita 
      contatore++;
      while (digitalRead(p3) == LOW);
      delay(50);
    }

  } else {
    delay(500);
    lcd.clear();
    lcd.setCursor(0, 0);

    if (passwordInserita == passwordCorretta) {   //se le password coincidono 
      lcd.print("PASS CORRETTA!");  //scrivo pass corretta 
      lcd.setCursor(0, 1);
      lcd.print("BENVENUTO");     //e sotto benvenuto 
      servo2.write(180);
      accessoConsentito = true;
      tentativiErrati = 0; // reset tentativi dopo successo

    } else {
      tentativiErrati++;
      accessoConsentito = false;

      if (tentativiErrati >= MAX_TENTATIVI) {    //se raggiunge il numero massimo di tentativi 
        // Blocco sistema
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("SISTEMA BLOCCATO");
        lcd.setCursor(0, 1);
        lcd.print("ACCESSO NEGATO");
        sistemaBloccato = true;
        delay(1000);
        return;
      } else {
        lcd.print("PASS ERRATA!");
        lcd.setCursor(0, 1);
        // Mostra tentativi rimasti
        lcd.print("Rimasti: "); 
        lcd.print(MAX_TENTATIVI - tentativiErrati);  //stampa il numero di tentativi rimasti 
      }
    }

    delay(3000);
    resettaSistema();
  }


  digitalWrite(trigPin, HIGH);
  delay(1);
  digitalWrite(trigPin, LOW);

  int durata   = pulseIn(echoPin, HIGH);
  int distanza = (durata / 2) / 29.1;

  Serial.println(distanza);

  if (distanza <= 50 && distanza >= 0) {

    if (!accessoConsentito) {
      tone(buzzpin, 500, 100);
      digitalWrite(led, HIGH);
      delay(20);
      digitalWrite(led, LOW);
      delay(20);
    }

  } else {
    digitalWrite(buzzpin, LOW);
    digitalWrite(led, LOW);
  }

  delay(200);
}


void resettaSistema() {
  contatore  = 0;
  passwordInserita = "";    //cancella la password 
  lcd.clear();          //pulisce il display
  lcd.print("Inserire Pass:");
  lcd.setCursor(0, 1);
}
