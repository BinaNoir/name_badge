// NeoPixel Ring simple sketch (c) 2013 Shae Erisson
// released under the GPLv3 license to match the rest of the AdaFruit NeoPixel library
#include <Adafruit_NeoPixel.h> // import library

// Which pin on the Arduino is connected to the NeoPixels?
#define PIN_LED            0
#define PIN_BUTTON         1

// How many NeoPixels are attached to the Arduino?
#define NUMPIXELS      8

// When we setup the NeoPixel library, we tell it how many pixels, and which pin to use to send signals.
// Note that for older NeoPixel strips you might need to change the third parameter--see the strandtest
// example for more information on possible values.
Adafruit_NeoPixel pixels = Adafruit_NeoPixel(NUMPIXELS, PIN_LED, NEO_GRB + NEO_KHZ800); // instantiate pixels object from Adafruit_NeoPixel class

int state = 0; // 0 for off, 1 for on
int time = 0; // animation time

// setup runs once at boot, void = function which returns nothing
void setup() {
  pixels.begin(); // This initializes the NeoPixel library.
  //configure pin 2 as an input and enable the internal pull-up resistor
  pinMode(PIN_BUTTON, INPUT_PULLUP); // built-in function
}

void loop() {

  // if button is pressed
  if(digitalRead(PIN_BUTTON) == LOW) {
    // flip state when button is pressed
    state = 1-state;

    // wait for button release
    while(digitalRead(PIN_BUTTON) == LOW);
  }

  
  if(state){
    for(int i=0;i<NUMPIXELS;i++){
      // calculate color components based on time and position of pixel index i
      // pixels.Color takes RGB values, from 0,0,0 up to 255,255,255
      // % 256 to keep values between 0 and 255
      uint8_t red   = (time + (i*64) +   0) % 256;
      uint8_t green = (time + (i*64) +  85) % 256;
      uint8_t blue  = (time + (i*64) + 170) % 256;

      // dimm by dividing by 16
      uint32_t color = pixels.Color(red/16, green/16, blue/16);
      
      pixels.setPixelColor(i, color); // Moderately bright green color.
    }
  }
  else{
    // turn all pixels off
    uint32_t color = pixels.Color(0,0,0);

    for(int i=0;i<NUMPIXELS;i++){
      // pixels.Color takes RGB values, from 0,0,0 up to 255,255,255
      pixels.setPixelColor(i, color); // Moderately bright green color.
    }
  }

  pixels.show(); // This sends the updated pixel color to the hardware.

  // advance time variable
  delay(20);
  time = time+1;
}


