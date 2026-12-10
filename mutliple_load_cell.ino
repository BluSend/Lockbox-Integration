#include <Adafruit_HX711.h>

const uint8_t ACTIVE[] = {0, 1};   // working cells, e.g. cells 1 and 2 wired, others no listed are disconnected
const uint8_t N_ACTIVE = sizeof(ACTIVE) / sizeof(ACTIVE[0]);

// Define the data and clock pins
const uint8_t DATA_PINS[4] = {2, 4, 6, 8}; 
const uint8_t CLOCK_PINS[4] = {3, 5, 7, 9};

int32_t raw_value[4] = {0, 0, 0, 0};
float value[4] = {0.0f, 0.0f, 0.0f, 0.0f};

// Parameters for converting raw value to gram
int32_t offset[4] = {0, 0, 0, 0}; // varies among different load cells
float factor[4] = {97.0f, 103.0f, 100.0f, 100.0f}; // temp counts/g, varies among different load cells

Adafruit_HX711 hx711[4] = {
  Adafruit_HX711(DATA_PINS[0], CLOCK_PINS[0]),
  Adafruit_HX711(DATA_PINS[1], CLOCK_PINS[1]),
  Adafruit_HX711(DATA_PINS[2], CLOCK_PINS[2]),
  Adafruit_HX711(DATA_PINS[3], CLOCK_PINS[3]),
};

int32_t readRaw(uint8_t i) {
  return hx711[i].readChannelBlocking(CHAN_A_GAIN_128);
}

void tare_cell(uint8_t i){
  for (uint8_t k = 0; k < 3; k++) {                 // discard first few readings
    readRaw(i);
  }
  int64_t sum = 0;
  const int N = 10;
  for (int k = 0; k < N; k++) {
    sum += readRaw(i);
  }
  offset[i] = (int32_t)(sum / N);
}

float raw2grams(uint8_t i, int32_t raw){
  float val = (float)(raw - offset[i]) / factor[i]; // grams

  /* if(val < 0){
    val = 0;
  } */ // uncomment this condition after testing has done
  return val;
}


void setup() {
  Serial.begin(115200);
  
  // Wait for serial port to connect
  while (!Serial) {
    delay(10);
  }
  
  Serial.println("Adafruit HX711 Test!");
  
  // Initialize the HX711
  for(uint8_t k=0;k<N_ACTIVE;k++){
    uint8_t i = ACTIVE[k];
    hx711[i].begin();
  }

  
  // clear library offset, tare each cell
  Serial.println("Taring...");
  for(uint8_t k=0;k<N_ACTIVE;k++){
     uint8_t i = ACTIVE[k];
     hx711[i].tareA(0);
  }
  

  // ---- Offset estimation (load cells must be EMPTY) ----
  Serial.println("Measuring offset... keep all load cells empty");
  delay(500); 
  for(uint8_t k=0;k<N_ACTIVE;k++){
    uint8_t i = ACTIVE[k];
    tare_cell(i);
  }

  for(uint8_t k=0;k<N_ACTIVE;k++){
      uint8_t i = ACTIVE[k];
      Serial.print("Offset ");
      Serial.print(i+1);
      Serial.print(" : ");
      Serial.println(offset[i]);
  }
  

  
}


void loop() {
  // Read every load sensor
  for(uint8_t k=0;k<N_ACTIVE;k++){
    uint8_t i = ACTIVE[k];
    raw_value[i] = readRaw(i);
    value[i] = raw2grams(i, raw_value[i]);

    Serial.print("Sensor ");
    Serial.println(i+1);
    Serial.print("Raw: ");
    Serial.print(raw_value[i]);
    Serial.print("      ");
    Serial.print("g: ");
    Serial.println(value[i]);

  }
  
  delay(500);
}
