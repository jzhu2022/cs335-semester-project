// If your target is limited in memory remove this macro to save 10K RAM
#define EIDSP_QUANTIZE_FILTERBANK 0
#define GREEN 23
#define THRESHOLD 0.8

#include <PDM.h>
#include <APA102.h>
#include <mphutela-project-1_inferencing.h>

// Global variables and definitions for LED strip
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

/** Audio buffers, pointers and selectors */
typedef struct {
  int16_t *buffer;
  uint8_t buf_ready;
  uint32_t buf_count;
  uint32_t n_samples;
} inference_t;

static inference_t inference;
static signed short sampleBuffer[2048];
static bool debug_nn = false;  // Set this to true to see e.g. features generated from the raw signal

void setup() {
  // Combined setup logic
  Serial.println("Setup started");
  Serial.begin(115200);
  while (!Serial)  // Wait for serial connection
    Serial.println("335 Final Project - Let's Get Wild!!!!!");

  // // Setup LED strip
  // for (int i = 0; i < ledCount; i++) {
  //   colors[i] = rgb_color(0, 0, 0);  // Initially turn off all LEDs
  // }
  // ledStrip.write(colors, ledCount, brightness);

  // summary of inferencing settings (from model_metadata.h)
  ei_printf("Inferencing settings:\n");
  ei_printf("\tInterval: %.2f ms.\n", (float)EI_CLASSIFIER_INTERVAL_MS);
  ei_printf("\tFrame size: %d\n", EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE);
  ei_printf("\tSample length: %d ms.\n", EI_CLASSIFIER_RAW_SAMPLE_COUNT / 16);
  ei_printf("\tNo. of classes: %d\n", sizeof(ei_classifier_inferencing_categories) / sizeof(ei_classifier_inferencing_categories[0]));

  if (microphone_inference_start(EI_CLASSIFIER_RAW_SAMPLE_COUNT) == false) {
    ei_printf("ERR: Failed to setup audio sampling\r\n");
    return;
  }

  pinMode(GREEN, OUTPUT);
  digitalWrite(GREEN, HIGH);
}

void solid(rgb_color c) {
  for (int i = 0; i < ledCount; i++) {
    colors[i] = c;
  }
  ledStrip.write(colors, ledCount, brightness);
  delay(10);
}

void clearStrip() {
  for (int i = 0; i < ledCount; i++) {
    colors[i] = rgb_color(0, 0, 0);
  }
  ledStrip.write(colors, ledCount, brightness);
}

void red() {
  solid(red_rgb);
}
void green() {
  solid(green_rgb);
}
void blue() {
  solid(blue_rgb);
}
void yellow() {
  solid(yellow_rgb);
}
void purple() {
  solid(purple_rgb);
}
void pink() {
  solid(pink_rgb);
}
void orange() {
  solid(orange_rgb);
}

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

int func = 0;

/**
 * @brief      Arduino main function. Runs the inferencing loop.
 */
void loop() {

  ei_printf("Starting inferencing in 5 seconds...\n");
  ei_printf("5...\n");
  delay(1000);
  ei_printf("4...\n");
  delay(1000);
  ei_printf("3...\n");
  delay(1000);
  ei_printf("2...\n");
  delay(1000);
  ei_printf("1...\n");
  delay(1000);

  ei_printf("Recording...\n");
  digitalWrite(GREEN, LOW);

  bool m = microphone_inference_record();
  if (!m) {
    ei_printf("ERR: Failed to record audio...\n");
    return;
  }

  digitalWrite(GREEN, HIGH);
  ei_printf("Recording done\n");

  signal_t signal;
  signal.total_length = EI_CLASSIFIER_RAW_SAMPLE_COUNT;
  signal.get_data = &microphone_audio_signal_get_data;
  ei_impulse_result_t result = { 0 };

  EI_IMPULSE_ERROR r = run_classifier(&signal, &result, debug_nn);
  if (r != EI_IMPULSE_OK) {
    ei_printf("ERR: Failed to run classifier (%d)\n", r);
    return;
  }

  // print the predictions
  ei_printf("Predictions ");
  ei_printf("(DSP: %d ms., Classification: %d ms., Anomaly: %d ms.)",
            result.timing.dsp, result.timing.classification, result.timing.anomaly);
  ei_printf(": \n");
  for (size_t ix = 0; ix < EI_CLASSIFIER_LABEL_COUNT; ix++) {
    if (result.classification[ix].value >= THRESHOLD) {
      if (result.classification[ix].label == "Sunset") {
        ei_printf("");
        ei_printf("Call %s \n", result.classification[ix].label);
        ei_printf("");
        sunset();
        func = 1;
        unsigned long startTime = millis();
        unsigned long duration = 5000;  // 5 secs
        while (millis() - startTime < duration) {
          sunset();
        }
      } else if (result.classification[ix].label == "Christmas") {
        ei_printf("");
        ei_printf("Call %s \n", result.classification[ix].label);
        ei_printf("");
        christmas();
        func = 2;
        unsigned long startTime = millis();
        unsigned long duration = 5000;  // 5 secs
        while (millis() - startTime < duration) {
          christmas();
        }
      } else if (result.classification[ix].label == "Patriotic") {
        ei_printf("");
        ei_printf("Call %s \n", result.classification[ix].label);
        ei_printf("");
        func = 3;
        unsigned long startTime = millis();
        unsigned long duration = 3000;  // 3 secs
        while (millis() - startTime < duration) {
          patriotic();
        }
      } else if (result.classification[ix].label == "Lets Get Wild") {
        ei_printf("");
        ei_printf("Call %s \n", result.classification[ix].label);
        ei_printf("");
        func = 4;
        unsigned long startTime = millis();
        unsigned long duration = 3000;  // 3 secs
        while (millis() - startTime < duration) {
          rave();
        }
      } else if (result.classification[ix].label == "Brighter") {
        ei_printf("");
        ei_printf("Call %s \n", result.classification[ix].label);
        ei_printf("");
        blue();
        brighter();
      } else if (result.classification[ix].label == "Dimmer") {
        ei_printf("");
        ei_printf("Call %s \n", result.classification[ix].label);
        ei_printf("");
        pink();
        dimmer();
        delay(3000);
      } else if (result.classification[ix].label == "Noise") {
        ei_printf("");
        ei_printf("Call %s \n", result.classification[ix].label);
        ei_printf("");
        switch (func) {
          case 1:
            {
              ei_printf("Sunset\n");
              sunset();
              break;
            }
          case 2:
            {
              ei_printf("Christmas\n");
              unsigned long start1 = millis();
              unsigned long duration1 = 5000;  // 5 secs
              while (millis() - start1 < duration1) {
                christmas();
              }
              break;
            }
          case 3:
            {
              ei_printf("Patriotic\n");
              unsigned long start2 = millis();
              unsigned long duration2 = 5000;  // 5 secs
              while (millis() - start2 < duration2) {
                patriotic();
              }
              break;
            }
          case 4:
            {
              ei_printf("Let's Get Wild\n");
              unsigned long start3 = millis();
              unsigned long duration3 = 5000;  // 5 secs
              while (millis() - start3 < duration3) {
                rave();
              }
              break;
            }
        }
      }
    }
  }
  delay(2000);
  clearStrip();

#if EI_CLASSIFIER_HAS_ANOMALY == 1
  ei_printf("    anomaly score: %.3f\n", result.anomaly);
#endif
}

/**
 * @brief      PDM buffer full callback
 *             Get data and call audio thread callback
 */
static void pdm_data_ready_inference_callback(void) {
  int bytesAvailable = PDM.available();

  // read into the sample buffer
  int bytesRead = PDM.read((char *)&sampleBuffer[0], bytesAvailable);

  if (inference.buf_ready == 0) {
    for (int i = 0; i < bytesRead >> 1; i++) {
      inference.buffer[inference.buf_count++] = sampleBuffer[i];

      if (inference.buf_count >= inference.n_samples) {
        inference.buf_count = 0;
        inference.buf_ready = 1;
        break;
      }
    }
  }
}

/**
 * @brief      Init inferencing struct and setup/start PDM
 *
 * @param[in]  n_samples  The n samples
 *
 * @return     { description_of_the_return_value }
 */
static bool microphone_inference_start(uint32_t n_samples) {
  inference.buffer = (int16_t *)malloc(n_samples * sizeof(int16_t));

  if (inference.buffer == NULL) {
    return false;
  }

  inference.buf_count = 0;
  inference.n_samples = n_samples;
  inference.buf_ready = 0;

  // configure the data receive callback
  PDM.onReceive(&pdm_data_ready_inference_callback);

  PDM.setBufferSize(4096);

  // initialize PDM with:
  // - one channel (mono mode)
  // - a 16 kHz sample rate
  if (!PDM.begin(1, EI_CLASSIFIER_FREQUENCY)) {
    ei_printf("Failed to start PDM!");
    microphone_inference_end();

    return false;
  }

  // set the gain, defaults to 20
  PDM.setGain(127);

  return true;
}

/**
 * @brief      Wait on new data
 *
 * @return     True when finished
 */
static bool microphone_inference_record(void) {
  inference.buf_ready = 0;
  inference.buf_count = 0;

  while (inference.buf_ready == 0) {
    delay(10);
  }

  return true;
}

/**
 * Get raw audio signal data
 */
static int microphone_audio_signal_get_data(size_t offset, size_t length, float *out_ptr) {
  numpy::int16_to_float(&inference.buffer[offset], out_ptr, length);

  return 0;
}

/**
 * @brief      Stop PDM and release buffers
 */
static void microphone_inference_end(void) {
  PDM.end();
  free(inference.buffer);
}

#if !defined(EI_CLASSIFIER_SENSOR) || EI_CLASSIFIER_SENSOR != EI_CLASSIFIER_SENSOR_MICROPHONE
#error "Invalid model for current sensor."
#endif
