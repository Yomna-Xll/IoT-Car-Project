#include <Servo.h>
#include <SoftwareSerial.h>

// المحركات
#define ENA 11
#define IN1 10
#define IN2 9
#define IN3 8
#define IN4 7
#define ENB 6

//  السنسور الامامي
const int trigPin = 4;
const int echoPin = 5;

// السنسور الخلفي
const int trigBack = A0;
const int echoBack = A1;

// السيرفو
const int servoPin = 12;
Servo myServo;

// البلوتوث (RX=2, TX=3)(يعني هنوصلهم عكس )
SoftwareSerial bt(2, 3);

// M = يدوي، A = تلقائي
char mode = 'M';

// السرعة الحالية السرعه الي هيبدا بيها التشغيل قبل ما اتحكم فيها (من 100 إلى 255)
int speedVal = 150;

// مدة اللفة (بالملي ثانية)
const int turnTime = 400;

// آخر حركة: F أمام، B خلف، N ولا حاجة
char lastMove = 'N';

// مسافة العائق (سم)
const int obstacleDistance = 25;
//بتتشغل مره واحده بتعطي التعريفات لكل حاجه وبسس
void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(trigBack, OUTPUT);
  pinMode(echoBack, INPUT);

//بتربط الاسم اللي في الكود بالبن الفعلي اللي السيرفو متوصل بيه في الدايرة
  myServo.attach(servoPin);
//بتخلي السينسور في بداية التشغيل يبدا من النص
  myServo.write(90);

//(بتشغل البلوتوث بسرعة 9600)
  bt.begin(9600);
  bt.println("RESET");
//(استنى ثانيه لحد ما كل حاجه تتوصل وبعد كدا ابدا التشغيل)
  delay(1000);
}

void loop() {
  // استقبال الأوامر من الموبايل
  if (bt.available()) {
    char cmd = bt.read();
    if (cmd == 'A') {
      mode = 'A';
      lastMove = 'N';
    }
    else if (cmd == 'M') {
      mode = 'M';
      stopRobot();
      lastMove = 'N';
    }
    else if (cmd == '+') {
      speedVal = speedVal + 25;
      if (speedVal > 255) speedVal = 255;
      applySpeed();
    }
    else if (cmd == '-') {
      speedVal = speedVal - 25;
      if (speedVal < 100) speedVal = 100;
      applySpeed();
    }
    else if (mode == 'M') {
      if (cmd == 'F') {
        moveForward(speedVal);
        lastMove = 'F';
      }
      else if (cmd == 'B') {
        moveBackward(speedVal);
        lastMove = 'B';
      }
      //انا الي مبدله الحروف علشان تبديل السلوك بيخلي العربيه تقف مش عارفين المشكله 
      else if (cmd == 'R') {   //بيلف شمال 
        char prevMove = lastMove;    // بيحفظ الحركه القديمه علشان يكمل عليها سواء  هي كانت ماشيه قدام او ورا 
        turnLeft();
        delay(turnTime);
        resumeMove(prevMove);
        //while (bt.available()) bt.read();
      }
      else if (cmd == 'L') {     //بيلف يمين
        char prevMove = lastMove;    // بيحفظ الحركه القديمه علشان يكمل عليها سواء  هي كانت ماشيه قدام او ورا 
        turnRight();
        delay(turnTime);
        resumeMove(prevMove);
        //while (bt.available()) bt.read();
      }
      else if (cmd == 'S') {
        stopRobot();
        lastMove = 'N';
      }
    }
  }

  //   الوضع اليدوي: لو ماشي قدام وفي عائق العربيه بتتفادى العاىق لوحدها وبعد كدا تكمل قدام 
  if (mode == 'M' && lastMove == 'F') {
    if (getDistance() < obstacleDistance) {
      avoidObstacle();
      moveForward(speedVal);
    }
  }
    // الوضع اليدوي: لو ماشي ورا وفي عائق خلفي
  if (mode == 'M' && lastMove == 'B') {
    if (getDistanceBack() < obstacleDistance) {
        avoidObstacleBack();
        moveBackward(speedVal);
    }
  }

  //  الوضع التلقائي العربيه ماشيه قدام علطول ولو قايلت عاىث يتطبق الداله وتتفاداه
  if (mode == 'A') {
    if (getDistance() > obstacleDistance) {
      moveForward(speedVal);
    } else {
      avoidObstacle();
    }
  }
}

// تطبيق السرعة الجديدة فوراً على الحركة الحالي
void applySpeed() {
  if (lastMove == 'F') moveForward(speedVal);
  else if (lastMove == 'B') moveBackward(speedVal);
}

// تجنب العائق الامامي (نفسه في اليدوي والتلقائي)
void avoidObstacle() {
  //وقف نص ثانيه
  stopRobot();
  delay(500);

  // بص يمين وشمال
  int distanceRight = lookRight();
  int distanceLeft = lookLeft();

  // ارجع لورا
  moveBackward(speedVal);
  delay(300);
  stopRobot();
  delay(200);

  //  لف للمكان الأوسع
  if (distanceRight > distanceLeft) turnRight();
  else turnLeft();
  delay(turnTime);
  stopRobot();
}
// تجنب العاىق الخلفي
void avoidObstacleBack() {
  stopRobot();
  delay(300);

  // لف شوية عشان تغير اتجاه الرجوع
  turnRight();
  delay(turnTime);
  stopRobot();
  delay(200);
}

// قياس المسافة
int getDistanceFrom(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10); //عدد النبضات الي بيبعتها في الميكروثانيه
  digitalWrite(trig, LOW);
  /*pulseIn :بيقيس الزمن اللي الصدى استغرقه عشان يرجع (مع timeout 30 مللي ثانية).
    لو مفيش صدى :(duration == 0) يرجع 200 سم، يعني "الطريق فاضي".
    سرعة الصوت ≈ 0.034 سم/ميكروثانية،(والقسمة على 2 لأن الموجة راحت وجت)*/
  long duration = pulseIn(echo, HIGH, 30000);
  if (duration == 0) return 200;
  return duration * 0.034 / 2;
}
int getDistance()     { return getDistanceFrom(trigPin, echoPin); }    // للسينسور الامامي 
int getDistanceBack() { return getDistanceFrom(trigBack, echoBack); }  // للسنسور الخلفي
// الرجوع للحركة القديمه بعد اللف
void resumeMove(char prev) {
  if (prev == 'F') {
    moveForward(speedVal);
  }
  else if (prev == 'B') {
    moveBackward(speedVal);
  }
  else {
    stopRobot();
  }
  lastMove = prev;
}

int lookRight() {
  myServo.write(20);//يمين
  delay(500);
  int dist = getDistance();
  myServo.write(90);
  delay(300);
  return dist;
  /*بيستنى 500 مللي ثانية لحد ما السيرفو يوصل، بيقيس المسافة، يرجعه للنص (90)، ويستنى 300، ويرجع القيمة.*/
}

int lookLeft() {
  myServo.write(160);//شمال 
  delay(500);
  int dist = getDistance();
  myServo.write(90);
  delay(300);
  return dist;
  /*بيستنى 500 مللي ثانية لحد ما السيرفو يوصل، بيقيس المسافة، يرجعه للنص (90)، ويستنى 300، ويرجع القيمة.*/
}

// تعريف حركة المحركات الاربعه في كل الحالات 
void moveForward(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}
void turnRight() {
  analogWrite(ENA, speedVal);
  analogWrite(ENB, speedVal);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  analogWrite(ENA, speedVal);
  analogWrite(ENB, speedVal);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopRobot() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
   digitalWrite(IN4, LOW);
}