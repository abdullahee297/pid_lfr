void right(int l, int r){
  // HAVE TO CHECK ON THE TRACK WHICH SENSOR VALUE COMES
  while(sensorDigital[2] != 1){
    motor(l, -r);
    read_black_line();
    direction = "Straight";
  }
}

void left(int l, int r){
  //SAME HERE THE SENSOR VALUE IS CHANGED
  while(sensorDigital[4] != 1){
    motor(-l, r);
    read_black_line();
    direction = "Straight";
  }
}

void hard_stop(){
  while(1) motor(0,0);
}

void stop() {
  motor(0, 0);
}

void distance_calibration(uint16_t test_time){
  unsigned long starttime = millis();
  while (millis() - starttime < test_time){
    motor(base_speed, base_speed);    //forward movement
    delay(1);
  }
  motor(0,0);   //stop the motor
}

void distance(uint16_t dist) {
  float time_per_cm = (float)test_time / (float)measured_distance;    // time per cm = 1000 / 30 = 30.30

  unsigned long movetime = (unsigned long)(dist * time_per_cm);       // move time = 10 * 30.30 = 303
  unsigned long starttime = millis();

  while (millis() - starttime < movetime) {
    motor(base_speed, base_speed);
    delay(1);    // stabilizes the loop
  }
}



/*
void distance(uint16_t dist){
  int time_per_cm = test_time / measured_distance;
  unsigned long movetime = dist * time_per_cm;
  unsigned long starttime = millis();

  while (millis() - starttime < movetime){
    motor(base_speed, base_speed);      //forward movement
  }
}
*/