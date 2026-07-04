/*
Code adapted from the Rainbow example of the APA102 library 
*/

#include <APA102.h>

const int dataPin = 5;
const int clockPin = 6;

APA102<dataPin, clockPin> ledStrip;

const int ledCount = 30;

rgb_color colors[ledCount];

rgb_color red_rgb = rgb_color(255, 0, 0);
rgb_color green_rgb = rgb_color(0, 255, 0);
rgb_color blue_rgb = rgb_color(0, 0, 255);
rgb_color yellow_rgb = rgb_color(255, 255, 0);
rgb_color purple_rgb = rgb_color(106, 12, 131);
rgb_color pink_rgb = rgb_color(255, 0, 127);
rgb_color white_rgb = rgb_color(255, 255, 255);
rgb_color orange_rgb = rgb_color(136, 48, 0);
rgb_color engineering_rgb = rgb_color(191, 51, 23);
rgb_color madder_rgb = rgb_color(160, 11, 31);
rgb_color cornell_rgb = rgb_color(176, 31, 27);
rgb_color dark_purple_rgb = rgb_color(28, 10, 25);
rgb_color rich_black_rgb = rgb_color(1, 2, 13);

rgb_color sunset_rgb[6] = { orange_rgb, engineering_rgb, cornell_rgb, madder_rgb, dark_purple_rgb, rich_black_rgb };
rgb_color christmas_rgb[4] = { red_rgb, green_rgb, white_rgb, blue_rgb };
rgb_color patriotic_rgb[3] = { red_rgb, white_rgb, blue_rgb };
rgb_color rave_rgb[6] = { red_rgb, white_rgb, yellow_rgb, blue_rgb, purple_rgb, green_rgb };

// Set the brightness to use (the maximum is 31).
int brightness = 6;

void solid(rgb_color c) {
  for (int i = 0; i < ledCount; i++) {
    colors[i] = c;
  }

  ledStrip.write(colors, ledCount, brightness);
  delay(10);
}

void red() {solid(red_rgb);}
void green() {solid(green_rgb);}
void blue() {solid(blue_rgb);}
void yellow() {solid(yellow_rgb);}
void purple() {solid(purple_rgb);}
void pink() {solid(pink_rgb);}
void orange() {solid(orange_rgb);}

void sunset() {
  int time = millis() >> 9;

  for (int i = 0; i < ledCount; i++) {
    colors[i] = sunset_rgb[((i + time) % 30) / 5];
  }

  ledStrip.write(colors, ledCount, brightness);
}

void christmas() {
  int time = millis() >> 9;

  for (int i = 0; i < ledCount; i++) {
    colors[i] = christmas_rgb[(i + time) % 4];  //[((i/3)+time)%4]
  }

  ledStrip.write(colors, ledCount, brightness);
}

void patriotic() {
  int time = millis() >> 9;

  for (int i = 0; i < ledCount; i++) {
    colors[i] = patriotic_rgb[(i + time) % 3];
  }

  ledStrip.write(colors, ledCount, brightness);
}

void rave() {
  int time = millis() >> 8;

  for (int i = 0; i < ledCount; i++) {
    colors[i] = rave_rgb[time % 6];
  }

  ledStrip.write(colors, ledCount, brightness);
}

void brighter() {
  brightness = brightness > 26 ? brightness : brightness + 5;
  ledStrip.write(colors, ledCount, brightness);
}
void dimmer() {
  brightness = brightness < 6 ? brightness : brightness - 5;
  ledStrip.write(colors, ledCount, brightness);
}

void setup(){}

void loop() {
  rave();
}
