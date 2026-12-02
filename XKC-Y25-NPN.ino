#define SENSOR_WATER_IO           A3    
#define VALVE_WATER_IO           10
#define VALVE_HYDRO_IO           11 

int sensorValue = 0;
const uint16_t DELAY_FILL_WATER = 500;//in ms
const uint16_t DELAY_AFTER_FILL_WATER = 1000;//in ms

// פונקציית מילוי חכמה שנסגרת ברגע זיהוי מים
void FILL_WATER() {
  digitalWrite(VALVE_WATER_IO, HIGH);
  Serial.print("adding water");
  delay(DELAY_FILL_WATER);
  digitalWrite(VALVE_WATER_IO, LOW);
  Serial.print("stopping adding water");
  delay(DELAY_AFTER_FILL_WATER);
}

void setup() {
  pinMode(SENSOR_WATER_IO, INPUT_PULLUP); // חיישן עם PULLUP
  pinMode(VALVE_WATER_IO, OUTPUT);        // ברז מים
  pinMode(VALVE_HYDRO_IO, OUTPUT); 
  
  digitalWrite(VALVE_WATER_IO, LOW);     // וודא שהברז סגור בהתחלה
  
  Serial.begin(9600);
  Serial.println("System Initialized.");
}

void loop() {
  sensorValue = digitalRead(SENSOR_WATER_IO);
  
  if (sensorValue == LOW) { 
    Serial.println("Water Level Detected - Tank Full");
  } else {
    Serial.println("Water Level Not Detected - Filling...");
    FILL_WATER(); // יכנס לפה, ימלא, ויצא בשנייה שהמים יגעו בחיישן
  }
  
  delay(500); 
}