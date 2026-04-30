//Description
//The purpose of the lab is to keep track of the number of times a button is pressed. 
//The count to presses is displayed as a 4-bit binary number using 4 red LEDs and a 7-Segment display

bool blinkState = true;
unsigned long previousTime = 0;
unsigned long interval = 5000;

//assignment of pins for LEDs, 7-Segment display and the button
int MSB = 6;
int LED4 = 5;
int LED3 = 4;
int LSB = 3;

volatile int D0 = 0;
volatile int D1 = 0;
volatile int D2 = 0;
volatile int D3 = 0;

int button = 2;
volatile int counter = 0;

int a = 8;
int b = 7;
int c = 13;
int d = 12;
int e = 11;
int f = 9;
int g = 10;

volatile int A = 0;
volatile int B = 0;
volatile int C = 0;
volatile int D = 0;
volatile int E = 0;
volatile int F = 0;
volatile int G = 0;

// Interrupt Service Routine
void handleButtonPress()
{
  counter++;

  if (counter > 15)
    counter = 0;

  switch(counter){
    case 0:  A=B=C=D=E=F=1; G=0; D3=D2=D1=D0=0; break;
    case 1:  B=C=1; A=D=E=F=G=0; D3=D2=D1=0; D0=1; break;
    case 2:  A=B=D=E=G=1; C=F=0; D3=D2=D0=0; D1=1; break;
    case 3:  A=B=C=D=G=1; E=F=0; D3=D2=0; D1=D0=1; break;
    case 4:  B=C=F=G=1; A=D=E=0; D3=D1=D0=0; D2=1; break;
    case 5:  A=C=D=F=G=1; B=E=0; D3=D1=0; D2=D0=1; break;
    case 6:  A=C=D=E=F=G=1; B=0; D3=0; D2=D1=1; D0=0; break;
    case 7:  A=B=C=1; D=E=F=G=0; D3=0; D2=D1=D0=1; break;
    case 8:  A=B=C=D=E=F=G=1; D3=1; D2=D1=D0=0; break;
    case 9:  A=B=C=D=F=G=1; E=0; D3=1; D2=D1=0; D0=1; break;
    case 10: A=B=C=E=F=G=1; D=0; D3=1; D2=0; D1=1; D0=0; break;
    case 11: C=D=E=F=G=1; A=B=0; D3=1; D2=0; D1=D0=1; break;
    case 12: A=D=E=F=1; B=C=G=0; D3=1; D2=1; D1=D0=0; break;
    case 13: B=C=D=E=G=1; A=F=0; D3=1; D2=1; D1=0; D0=1; break;
    case 14: A=D=E=F=G=1; B=C=0; D3=1; D2=1; D1=1; D0=0; break;
    case 15: A=E=F=G=1; B=C=D=0; D3=D2=D1=D0=1; break;
  }

  previousTime = millis();   // restart blinking timer
  blinkState = true;         // start with LEDs ON
}

void setup()
{
  pinMode(MSB, OUTPUT);
  pinMode(LED4, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LSB, OUTPUT);

  pinMode(a, OUTPUT);
  pinMode(b, OUTPUT);
  pinMode(c, OUTPUT);
  pinMode(d, OUTPUT);
  pinMode(e, OUTPUT);
  pinMode(f, OUTPUT);
  pinMode(g, OUTPUT);

  pinMode(button, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(button), handleButtonPress, FALLING);
}

void loop()
{
  // UPDATE 7 SEGMENT
  digitalWrite(a,A);
  digitalWrite(b,B);
  digitalWrite(c,C);
  digitalWrite(d,D);
  digitalWrite(e,E);
  digitalWrite(f,F);
  digitalWrite(g,G);

  // Using millis () function to control blinking
  unsigned long currentTime = millis();

  if (currentTime - previousTime >= interval)
  {
    previousTime = currentTime;
    blinkState = !blinkState;
  }

  // LED output
  if(blinkState){
    digitalWrite(MSB, D3);
    digitalWrite(LED4, D2);
    digitalWrite(LED3, D1);
    digitalWrite(LSB, D0);
  }
  else{
    digitalWrite(MSB, LOW);
    digitalWrite(LED4, LOW);
    digitalWrite(LED3, LOW);
    digitalWrite(LSB, LOW);
  }
}