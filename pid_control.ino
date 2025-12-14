void pid_controller(int base_speed, int p, int d) {
  read_black_line();

  if (SumOnSensor <= 2) line_position = sensorWeight / SumOnSensor;
  error = center_position - line_position;

  switch (bitValue) {
    //left side detection
    case 0b10000: direction = "left"; break;
    case 0b11000: direction = "left"; break;
    case 0b11100: direction = "left"; break;
    //right side detection
    case 0b00001: direction = "right"; break;
    case 0b00011: direction = "right"; break;
    case 0b00111: direction = "right"; break;

    case 0b00100: direction = "Straight"; break;

  }

  //turn execution when all the sensor on the white surface.
  if (bitValue == 0) {
    distance(2);
    error = 0;
    if (direction != "straight") {  //if the direction is either left or right
      delay(delay_before_turn);

      if (direction == "right") {
        //right turn logic
        right(turnspeed, turnspeed);
      } else {
        //left turn logic
        left(turnspeed, turnspeed);
      }

    }
  } else if (bitValue == 31) {
    //stop, T intersection, Cross intersection.
    digitalWrite(led, HIGH);    //led on when all black
    distance(5);                //move 10cm forward.
    read_black_line();          //then read sensor value
    while (bitValue == 31) {  //if sensor value still on black line. that means its stop point
      stop();                   //then robot stop
      read_black_line();        //update sensor if it's changing or not.
    }
    if (bitValue == 0) {
      direction = "left";  //turn for T intersection.
    } else {
      //if (bitValue > 0 && bitValue < 31) {
        direction = "straight";  //for Cross intersection
      //}
    }
  }

  
  //bitsensor data in binary
  for (int i = 5; i > 0; i--) {  //display bitValue data in binary
    Serial.print(String(bitRead(bitValue, i)));
  }

  Serial.print("   Direction: " + String(direction));
  Serial.println();

  derivative = error - prev_error;
  int right_motor_correction = base_speed + (error * p + derivative * d);
  int left_motor_correction = base_speed - (error * p + derivative * d);
  prev_error = error;


  /*
  for (int i = 7; i >= 0; i--) {  //display bitsensor data
    Serial.print(String(bitRead(bitSensor, i)));
  }

  Serial.print("  Wright: " + String(sensorWight));
  Serial.print("  Error: " + String(error));
  Serial.print("  Correction Speed: " + String(left_motor_correction) + ", " + String(right_motor_correction));
  Serial.println();
  */

  motor(left_motor_correction, right_motor_correction);
}