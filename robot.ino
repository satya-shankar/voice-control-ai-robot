/* Smart Voice Control AI Robot - Arduino UNO + HC-05 + L298N + HC-SR04 + optional IR sensors */
#include <SoftwareSerial.h>
SoftwareSerial bluetooth(2, 3); // RX, TX
const byte IN1=5, IN2=6, IN3=9, IN4=10;
const byte TRIG_PIN=11, ECHO_PIN=12, LEFT_IR=A0, RIGHT_IR=A1;
const int OBSTACLE_LIMIT_CM=20;
const unsigned long ECHO_TIMEOUT_US=25000UL;
const bool LINE_IS_LOW=true; // Calibrate for your IR modules
bool lineMode=false;
unsigned long lastLineCheck=0;

void stopMotors(){
  digitalWrite(IN1,LOW); digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW); digitalWrite(IN4,LOW);
}
long readDistanceCm(){
  digitalWrite(TRIG_PIN,LOW); delayMicroseconds(3);
  digitalWrite(TRIG_PIN,HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN,LOW);
  unsigned long duration=pulseIn(ECHO_PIN,HIGH,ECHO_TIMEOUT_US);
  if(duration==0) return -1;
  return (long)(duration*0.0343/2.0);
}
bool obstacleAhead(){
  long cm=readDistanceCm();
  return (cm<0 || cm<=OBSTACLE_LIMIT_CM); // fail-safe: invalid echo blocks forward
}
void forward(){
  if(obstacleAhead()){ stopMotors(); bluetooth.println("BLOCKED: obstacle or invalid echo"); return; }
  digitalWrite(IN1,HIGH); digitalWrite(IN2,LOW);
  digitalWrite(IN3,HIGH); digitalWrite(IN4,LOW);
}
void backward(){
  digitalWrite(IN1,LOW); digitalWrite(IN2,HIGH);
  digitalWrite(IN3,LOW); digitalWrite(IN4,HIGH);
}
void leftTurn(){
  digitalWrite(IN1,LOW); digitalWrite(IN2,HIGH);
  digitalWrite(IN3,HIGH); digitalWrite(IN4,LOW);
}
void rightTurn(){
  digitalWrite(IN1,HIGH); digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW); digitalWrite(IN4,HIGH);
}
bool seesLine(byte pin){
  int v=digitalRead(pin); return LINE_IS_LOW ? v==LOW : v==HIGH;
}
void runLineMode(){
  if(millis()-lastLineCheck<40) return;
  lastLineCheck=millis();
  if(obstacleAhead()){ stopMotors(); return; }
  bool left=seesLine(LEFT_IR), right=seesLine(RIGHT_IR);
  if(left && right) forward();
  else if(left && !right) leftTurn();
  else if(!left && right) rightTurn();
  else stopMotors(); // line lost
}
void handleCommand(char c){
  switch(c){
    case 'F': lineMode=false; forward(); break;
    case 'B': lineMode=false; backward(); break;
    case 'L': lineMode=false; leftTurn(); break;
    case 'R': lineMode=false; rightTurn(); break;
    case 'S': lineMode=false; stopMotors(); break;
    case 'A': lineMode=true; stopMotors(); break;
    case '\r': case '\n': case ' ': break;
    default: bluetooth.println("Unknown command"); break;
  }
}
void setup(){
  pinMode(IN1,OUTPUT); pinMode(IN2,OUTPUT); pinMode(IN3,OUTPUT); pinMode(IN4,OUTPUT);
  pinMode(TRIG_PIN,OUTPUT); pinMode(ECHO_PIN,INPUT);
  pinMode(LEFT_IR,INPUT); pinMode(RIGHT_IR,INPUT);
  stopMotors(); Serial.begin(9600); bluetooth.begin(9600);
  bluetooth.println("Smart Voice Control AI Robot ready");
}
void loop(){
  while(bluetooth.available()>0) handleCommand((char)bluetooth.read());
  if(lineMode) runLineMode();
}