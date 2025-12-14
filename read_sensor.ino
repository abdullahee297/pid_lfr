void read_black_line() {
  SumOnSensor = 0;
  sensorWeight = 0;
  bitValue = 0;

  for (int i = 0; i < sensorNumber; i++) {
    delayMicroseconds(20);
    sensorADC[i] = analogRead(sensorPin[i]);

// avg here for the calibration

  if(sensorADC[i] > 600){
    sensorADC[i] = 0;
  } else if(sensorADC[i] < 300){
    sensorADC[i] = 1000;
  }

  if(sensorADC[i] > threshold){
    sensorDigital[i] = 1;
  } else {
    sensorDigital[i] = 0;
    }

    SumOnSensor += sensorDigital[i];
    sensorWeight += sensorDigital[i] * weigthValue[i];
    bitValue += sensorDigital[i] * bitWeight[4 - i];

    //Serial.print(sensorADC[i]);
    Serial.print(sensorDigital[i]);
    //Serial.print('\t');
  }
  Serial.print(" " + String(SumOnSensor) + " " + String(sensorWeight)+ " " +String(bitValue));
  Serial.println();
}
