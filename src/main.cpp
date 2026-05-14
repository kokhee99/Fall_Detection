#include <Adafruit_NeoPixel.h>  //Includes the Adafruit NeoPixel library for controlling addressable RGB LEDs

#define LED_PIN D0          // Data pin connected to the NeoPixel LED strip
#define BUTTON_PIN D1  // Pin connected to a push button
#define NUM_LEDS 30       //Total number of LEDs in the strip

//Creates a NeoPixel object named strip
//Configures: 30 LEDs, data on pin D0, using GRB color order at 800 KHz
Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

int buttonState = 0;  // initial button state
int colorIndex = 0;    // initial colorindex (0=off, 1=red, 2=green, 3=blue)

uint32_t colors[] = {		//Stores 4 color options in an array
  strip.Color(0, 0, 0),   		//Off
  strip.Color(255, 0, 0), 		//Red
  strip.Color(0, 255, 0), 		//Green
  strip.Color(0, 0, 255)};		//Blue

 void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // Button reads HIGH when not pressed, LOW when pressed
  strip.begin(); 	// Prepares the NeoPixel for communicatio
  strip.show();  	// Updates LEDs with current color data (initially all off)
}

void loop() {
  buttonState = digitalRead(BUTTON_PIN); 	//Read button (LOW=pressed)
 
 if (buttonState == LOW) {		// When button is pressed
    colorIndex = (colorIndex + 1) % 4;	// Modulo operation: Cycle through 0,1,2,3,0,1...
    for (int i = 0; i < NUM_LEDS; i++)	// Loop through all 30 LEDs
      strip.setPixelColor(i, colors[colorIndex]);	// Set each LED to current color
   
    strip.show(); 	// Update the physical LED strip
    delay(500);	// Debounce delay (prevents multiple triggers)
  }
}
