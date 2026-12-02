// Libaries
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// NRF24L01 CONNECTIONS
// CE   -> Pin 7
// CSN  -> Pin 8
// MOSI -> Pin 11
// MISO -> Pin 12
// SCK  -> Pin 13
// VCC  -> 3.3V
// GND  -> GND
RF24 radio(7, 8);

// Wireless address 
const byte address[6] = "00001";

// Button connection 
//text button 
const int button1 = 2;
//phonecall button
const int button2 = 3;
//email button
const int button3 = 4;

// Message variable 
int message = 0;

void setup() {

// Start serial monitor 
  Serial.begin(115200);
  delay(5000);

// start NRF24L01 Transmitter 
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();

  Serial.println("Transmitter Ready");

// set Button pin as INPUT
//INPUT_PULLUP is button connects between pin and GND 
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(button3, INPUT_PULLUP);

  Serial.println("entering loop" );
}

void loop() {

// Text Message button 
  if(digitalRead(button1) == LOW)
  {
    message = 1;
    radio.write(&message, sizeof(message));
    Serial.println("message 1 sent" );

    while(digitalRead(button1) == LOW)
    // Delay keeps from sending multiple signals 
    {delay(10);
    }
    delay(250);

  }
  // Phone call button 
  if(digitalRead(button2) == LOW)
  {
    message = 2;
    radio.write(&message, sizeof(message));
    Serial.println("message 2 sent" );

    while(digitalRead(button2) == LOW)
    {delay(10);
    }
    delay(250);

  }
  //Other notification button 
  if(digitalRead(button3) == LOW)
  {
    message = 3;
    radio.write(&message, sizeof(message));
    Serial.println("message 3 sent" );

    while(digitalRead(button1) == LOW)
    {delay(10);
    }
    delay(250);
    
  }
}