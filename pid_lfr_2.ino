// ******** Sensor pins **********
#define s1 A0
#define s2 A1
#define s3 A2
#define s4 A3
#define s5 A4

//**********MOTOR PINS*************
#define right_motor_forward 10  //IN1
#define right_motor_backward 8  //IN2
#define left_motor_forward 5    //IN3
#define left_motor_backward 6   //IN4

//speed control pins (PWM)
#define right_motor_speed 9  //EnA
#define left_motor_speed 3   //EnB

#define button1 2
#define button2 12

#define led 13

#define sensorNumber 5

int sensorPin[sensorNumber] = {A0, A1, A2, A3, A4};
int sensorADC[sensorNumber];
int sensorDigital[sensorNumber];
int threshold = 500;

int SumOnSensor;
int sensorWeight;
int weigthValue[sensorNumber] = {10, 20, 30, 40, 50};
int bitValue;
int bitWeight[sensorNumber] = {1, 2, 4, 8, 16};

float line_position;
float error;
float center_position = 30;
float derivative, prev_error;

int base_speed = 180;
int kp = 8;
int kd = 100;

#define turnspeed 130           // turn speed, for slow reduce it
#define delay_before_turn 50    // to move forward after te line

uint16_t test_time = 1000;     //500 milli second, adjust for the required distance
int measured_distance = 30;   //30cm

String direction = "Straight";

void setup(){
  Serial.begin(9600);
  pinMode(s1, INPUT);
  pinMode(s2, INPUT);
  pinMode(s3, INPUT);
  pinMode(s4, INPUT);
  pinMode(s5, INPUT);

  pinMode(left_motor_forward, OUTPUT);
  pinMode(left_motor_backward, OUTPUT);
  pinMode(right_motor_forward, OUTPUT);
  pinMode(right_motor_backward, OUTPUT);

  pinMode(left_motor_speed, OUTPUT);
  pinMode(right_motor_speed, OUTPUT);


  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);

  pinMode(led, OUTPUT);

}

void loop(){
  if(digitalRead(button1) == 0){
    while(1){
      read_black_line();
      //distance(10);
      //side_calibration();
      //distance_calibration(test_time);
    }
  }
  if(digitalRead(button2) == 0){
    while(1){
      //motor(200, 200);
      pid_controller(base_speed, kp, kd);
      //distance_calibration(500);
      
      //distance(10);

    }
  }
  
  
  //read_black_line();
  //motor(200, 200);
  //side_calibration();
  //pid_controller(base_speed, kp, kd);

}