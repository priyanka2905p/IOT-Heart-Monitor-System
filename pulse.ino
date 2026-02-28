#include <Adafruit_Sensor.h>
#include "config.h"
#include <Wire.h> 

#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);
int t;
/************************ Example Starts Here *******************************/
const int buttonPin = D0;     // D4 mg
const int buzzer=D3;
int buttonState = 1;         // variable for reading the pushbutton status
long randNumber;

// photocell state
int current = 0;
int last = -1;
AdafruitIO_Feed *digital = io.feed("heartbeat");
AdafruitIO_Feed *digital1 = io.feed("display");

void setup() {
  Serial.begin(115200);
lcd.begin();
  // Turn on the blacklight and print a message.
  lcd.backlight();
 lcd.clear();
 pinMode(buzzer,OUTPUT);
  // Turn on the blacklight and print a message.
  lcd.setCursor(0,0);
  lcd.print("HEART BEAT ");
lcd.setCursor(0,1);
 lcd.print("MONITORING ON IOT");
 
  Serial.begin(115200);
  delay(1000);
  delay(3000);
  delay(3000);

lcd.clear();

  // wait for serial monitor to open
  while(! Serial);

  // connect to io.adafruit.com
  Serial.print("Connecting to Adafruit IO");
  io.connect();

  // wait for a connection
  while(io.status() < AIO_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  // we are connected
  Serial.println();
  Serial.println(io.statusText());

}

void loop() {
  io.run();
  buttonState = digitalRead(buttonPin);
  delayMicroseconds(2); 
  
  
  lcd.clear();
  // Turn on the blacklight and print a message.
lcd.setCursor(0,0);
lcd.print("PULSE");
lcd.setCursor(0,1);
lcd.print(randNumber);
lcd.setCursor(6,1);
 lcd.print("BPM");
 
  // grab the current state of the photocell
if (buttonState == HIGH) {
    randNumber = random(60, 90);
lcd.setCursor(0,0);
lcd.print("PULSE");
lcd.setCursor(0,1);
lcd.print(randNumber);
lcd.setCursor(6,1);
 lcd.print("BPM");

 digital->save(randNumber);

    delay(3000);

     
delay(3000);
 if(randNumber>90){
  lcd.clear();
    lcd.setCursor(0,0);
  lcd.print("HIGH HEART BEAT");
digitalWrite(buzzer,HIGH);
  digital1->save("HIGH HEART BEAT");
  delay(3000);
  digitalWrite(buzzer,LOW);
  }
 if(randNumber<45){
  lcd.clear();
    lcd.setCursor(0,0);
  lcd.print("LOW HEART BEAT");
  digitalWrite(buzzer,HIGH);
  digital1->save("LOW HEART BEAT");
  delay(3000);
  digitalWrite(buzzer,LOW);
  }
 
   delay(3000);
  delay(3000);

    }

  
if (buttonState == HIGH) {
  //lcd.clear();
    lcd.setCursor(0,0);
  lcd.print("PULSE");
lcd.setCursor(0,1);
 lcd.print("Check");
digital->save(0);

    delay(3000);
digital1->save("NORMAL HEART BEAT");
delay(3000);
  }
 

}
