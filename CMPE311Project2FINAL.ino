unsigned long previousTimeLed1;
unsigned long previousTimeLed2;
unsigned long intervalLed1 = 1000;  // Default interval for LEDs
unsigned long intervalLed2 = 1000;

bool waitingForLed = true; //variables that help keep track of states
bool waitingForInterval = false;
int selectedLed = 0;

void User_Input(); //functions for each state of the state machine so that the orocess can be asynchronous 
void BlinkLED1();
void BlinkLED2();

typedef void (*TaskPtr)(); //type to make the pointers for each function
TaskPtr tasks[] = { User_Input, BlinkLED1, BlinkLED2 }; //array for the function pointers to be incremented through for the cyclic executive 
const int NUM_TASKS = sizeof(tasks) / sizeof(tasks[0]);

void setup()
{
  pinMode(2, OUTPUT); //setting the output pins to be correct pins
  pinMode(3, OUTPUT);
  Serial.begin(9600);
  Serial.setTimeout(3000);

  digitalWrite(2, LOW); //start with the leds off 
  digitalWrite(3, LOW);

  previousTimeLed1 = millis(); 
  previousTimeLed2 = millis();

  Serial.print("Which LED? (1 or 2): ");
}

void loop()
{
  for (int i = 0; i < NUM_TASKS; i++) //loop that increments through the functions, cyclic executive step
  {
    (*tasks[i])();   // Call each function in round-robin order
  }
}

void User_Input() 
{
  if (Serial.available() > 0)
  {
    if (waitingForLed) //state for LED
    {
      while (Serial.available() > 0)
      {
        int pk = Serial.peek();
        if (pk >= '0' && pk <= '9') break; //input validation
        Serial.read();
      }
      if (Serial.available() > 0)
      {
        int pk = Serial.peek();
        if (pk >= '0' && pk <= '9') //input validation
        {
          int led = Serial.parseInt();
          Serial.println(led);
          if (led == 1 || led == 2) //input validation
          {
            selectedLed = led;
            Serial.print("What interval (in msec)? "); //change state here
            waitingForLed = false;
            waitingForInterval = true;
          }
          else
          {
            Serial.println("Invalid selection");
            Serial.print("Which LED? (1 or 2): ");
          }
        }
      }
    }
    else if (waitingForInterval) //state for interval
    {
      while (Serial.available() > 0)
      {
        int pk = Serial.peek();
        if (pk >= '0' && pk <= '9') break; //input validation
        Serial.read();
      }
      if (Serial.available() > 0)
      {
        int pk = Serial.peek();
        if (pk >= '0' && pk <= '9') //input validation
        {
          int interval = Serial.parseInt();
          Serial.println(interval);

          if (selectedLed == 1) //setting interval for the selected LED
            intervalLed1 = (unsigned long)interval;
          else if (selectedLed == 2)
            intervalLed2 = (unsigned long)interval;

          waitingForInterval = false;
          waitingForLed = true; // change state and reprompt
          Serial.print("Which LED? (1 or 2): ");
        }
      }
    }
  }
}

void BlinkLED1() // functions to blink the leds at the selected intervals 
{
  unsigned long currentTime = millis();
  if (currentTime - previousTimeLed1 >= intervalLed1)
  {
    previousTimeLed1 = currentTime;
    digitalWrite(2, !digitalRead(2));
  }
}

void BlinkLED2()
{
  unsigned long currentTime = millis();
  if (currentTime - previousTimeLed2 >= intervalLed2)
  {
    previousTimeLed2 = currentTime;
    digitalWrite(3, !digitalRead(3));
  }
}
