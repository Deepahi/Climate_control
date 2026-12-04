const int tempPin = A0;
const int motorPin = 9;

void setup() {
  Serial.begin(9600);
  pinMode(motorPin, OUTPUT);
}

void loop() {

  // Read TMP36
  int sensorValue = analogRead(tempPin);

  // Convert ADC reading to voltage
  float voltage = sensorValue * (5.0 / 1023.0);

  // TMP36: 500 mV at 0°C, 10 mV/°C
  float temperature = (voltage - 0.5) * 100.0;

  int pwmValue;

  // Below 27°C -> OFF
  if (temperature < 27.0) {
    pwmValue = 0;
  }

  // 40°C and above -> maximum speed
  else if (temperature >= 40.0) {
    pwmValue = 255;
  }

  // 27°C to 40°C -> linear speed increase
  else {
    pwmValue = (int)((temperature - 27.0) * 255.0 / 13.0);
  }

  // Set motor speed
  analogWrite(motorPin, pwmValue);

  // Required output format
  Serial.print("Temp: ");
  Serial.print(temperature, 1);
  Serial.print("C, PWM: ");
  Serial.println(pwmValue);

  delay(500);
}