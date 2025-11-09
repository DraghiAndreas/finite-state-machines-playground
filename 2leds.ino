const unsigned int LED1 = 3, LED2 = 5, BTN1 = 4, BTN2 = 2;
enum BTN_STATES {BTN_PRESSED, BTN_WAITING, BTN_RELEASED};
BTN_STATES btnState1 = BTN_RELEASED;
BTN_STATES btnState2 = BTN_RELEASED;

enum LED_STATES{OFF, ON, PULSE_SLOW, PULSE_FAST, SWITCH_SLOW, SWITCH_FAST};
LED_STATES led1 = OFF;
LED_STATES led2 = OFF;

// -- LED-TIMING -- 
const unsigned long pulseSlow = 35, pulseFast = 7;
const unsigned long switchSlow = 1000, switchFast = 200;
unsigned long oldLed1Time = 0;
unsigned long oldLed2Time = 0;
unsigned int i1 = 0, i2 = 0;
bool flag1 = false, flag2 = false;

unsigned long oldBtn1Time = 0;
unsigned long oldBtn2Time = 0;
const unsigned long btnTimeDelay = 70;


void setup() {
  pinMode(LED1,OUTPUT);
  pinMode(LED2,OUTPUT);
  pinMode(BTN1,INPUT_PULLUP);
  pinMode(BTN2,INPUT_PULLUP);
  Serial.begin(9600);
}

bool btnPressed(BTN_STATES * btnState,const unsigned int btn, unsigned long * oldTime){
  bool btnVal = false;
  unsigned long currentTime = millis();
  unsigned int reading = digitalRead(btn);

  switch(*btnState){
    case BTN_RELEASED:
        if(reading == LOW){
          *oldTime = currentTime;
          *btnState = BTN_WAITING;
        }
        break;
    case BTN_WAITING:
        if(currentTime - *oldTime >= btnTimeDelay){
          if(reading == LOW){
            *btnState = BTN_PRESSED;
            btnVal = true;
          } else {
            *btnState = BTN_RELEASED;
          }
        }
        break;
    case BTN_PRESSED:
        if(reading == HIGH){
          *btnState = BTN_RELEASED;
        }
  }
  return btnVal;
}

void stateAssert(LED_STATES * ledState){
  switch (*ledState){
    case OFF:
      *ledState = ON;
      break;
    case ON:
      *ledState = PULSE_SLOW;
      break;
    case PULSE_SLOW:
      *ledState = PULSE_FAST;
      break;
    case PULSE_FAST:
      *ledState = SWITCH_SLOW;
      break;
    case SWITCH_SLOW:
      *ledState = SWITCH_FAST;
      break;
    case SWITCH_FAST:
      *ledState = OFF;
      break;
  }
}

void visualAssert(LED_STATES * ledState, const unsigned int LED, unsigned long * oldTime, unsigned int * i, bool  * flag){
  unsigned long currentTime = millis();
  switch(*ledState){
    case OFF:
      digitalWrite(LED, LOW);
      break;
    case ON:
      digitalWrite(LED, HIGH);
      break;
    case PULSE_SLOW:
      if(currentTime - *oldTime >= pulseSlow){
        *oldTime = currentTime;
        if(!(*flag)){
          (*i)++;
        } else {
          (*i)--;
        }
        if(*i == 255 || *i == 0) *flag = !(*flag); 
        analogWrite(LED, *i);
      }
      break;
    case PULSE_FAST:
      if(currentTime - *oldTime >= pulseFast){
        *oldTime = currentTime;
        if(!(*flag)){
          (*i)++;
        } else {
          (*i)--;
        }
        if(*i == 255 || *i == 0) *flag = !(*flag); 
        analogWrite(LED, *i);
      }
      break;
    case SWITCH_SLOW:
      if(currentTime - *oldTime >= switchSlow){
        *oldTime = currentTime;
        if(*i < 255){
          *i = 255;
        } else {
          *i = 0;
        }
        analogWrite(LED, *i);
      }
      break;
    case SWITCH_FAST:
      if(currentTime - *oldTime >= switchFast){
        *oldTime = currentTime;
        if(*i < 255){
          *i = 255;
        } else {
          *i = 0;
        }
        analogWrite(LED, *i);
      }
      break;

  }
}

void loop() {
  if(btnPressed( &btnState1, BTN1, &oldBtn1Time)){
    stateAssert(&led1);
  }
  if(btnPressed( &btnState2, BTN2, &oldBtn2Time)){
    stateAssert(&led2);
  }
  visualAssert(&led1,LED1,&oldLed1Time,&i1, &flag1);
  visualAssert(&led2,LED2,&oldLed2Time,&i2, &flag2);
}
