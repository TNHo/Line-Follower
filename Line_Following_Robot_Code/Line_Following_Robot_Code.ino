/* ----------------------------------------------------
 * Project: Line Follower Robot
 * Programmer: TNHo
 * Date: 12/19/2025
 * 
 * ----------------------------------------------------
 * This program uses an Arduino UNO to control 
 * a Line-Following Robot.
 * We make use of photoresistors and use the
 * voltage divider expression to come up with
 * threshold values for the robot to function.
 *
 * ----------------------------------------------------
 */


int analogPin1 = 0; // analog port pin
int analogPin2 = 1; // analog port pin
int ADval1 = 0; // A/D value
int ADval2 = 0; // A/D value
int Vin = 5; // reference voltage
float Vout = 0; // measured voltage
float R2 = 10000; // resistance of R2
float RPG1 = 0; // resistance of photoresistor 1
float RPO1 = 0; // resistance of photoresistor 2
float buffer = 0; // variable for temporary storage
unsigned char mPin1 = 7; // motor control pin
unsigned char mPin2 = 4; // motor control pin

// Threshhold resistence
int RGHigh = 2500;
int RGLow = 1500;
int ROHigh = 1400;
int ROLow = 850;

void setup()
{
  Serial.begin(9600);
  pinMode(analogPin1, OUTPUT);
  pinMode(analogPin2, OUTPUT);
  pinMode(mPin1, OUTPUT);
  pinMode(mPin2, OUTPUT);
}

void loop()
{
  Serial.println("Start~");
  ADval1 = analogRead(analogPin1); //read the analog 
  ADval2 = analogRead(analogPin2); 
  Serial.println(ADval1);
  Serial.println(ADval2);

  if(ADval1 || ADval2)
    {
    // determine photores 1
    buffer = ADval1 * Vin;
    Vout = (buffer)/1023.0; // 10 bit AD conversion to get Vmeasured
    // determine R1
    RPG1 = (R2*Vin - Vout*R2)/(Vout);
    Serial.print("Vout: "); //print voltage value
    Serial.println(Vout);
    Serial.print("R1: "); //print resistor value
    Serial.println(RPG1);

    // determine photores 2
    Serial.print("ADval: "); //print AD value
    Serial.println(ADval2);
    buffer = ADval2 * Vin;
    Vout = (buffer)/1023.0; // 10 bit AD conversion to get Vmeasured
    // determine R1
    RPO1 = (R2*Vin - Vout*R2)/(Vout);
    Serial.print("Vout: "); //print voltage value
    Serial.println(Vout);
    Serial.print("R2: "); //print resistor value
    Serial.println(RPO1);

  // One big gigantic block of conditionals for EACH and EVERY motor on/off combinations
  // pin 1 is red, pin2 is blue
    if (RPG1 <= RGLow && RPO1 <= ROLow) {
    Serial.print("Case 1"); //print AD value
      digitalWrite(mPin1, HIGH); // motor on
      digitalWrite(mPin2, HIGH); // motor on
      delay(60);
      digitalWrite(mPin1, LOW); // motor off
      digitalWrite(mPin2, LOW); // motor off
    } else if (RPG1 <= RGLow && RPO1 > ROLow) { // if over high threshold, turn motor on
    Serial.print("Case 2"); //print AD value
      digitalWrite(mPin2, LOW); // motor off
      digitalWrite(mPin1, HIGH); // motor on
      delay(60);
      digitalWrite(mPin1, LOW); // motor off
    } else if (RPO1 <= ROLow && RPG1 > RGLow) {
    Serial.print("Case 3"); //print AD value
      digitalWrite(mPin2, HIGH); // motor on
      digitalWrite(mPin1, LOW); // motor off
      Serial.print("On!"); 
      delay(60);
      Serial.print("Off!"); 
      digitalWrite(mPin2, LOW); // motor off
    } else if(RPG1 > RGHigh && RPO1 > ROHigh) {
    Serial.print("Case 4"); //print AD value
      digitalWrite(mPin1, LOW); // motor off
      digitalWrite(mPin2, LOW); // motor off
    } else if(RPG1 > RGHigh) {
    Serial.print("Case 5"); //print AD value
      digitalWrite(mPin1, LOW); // motor off
    } else if(RPO1 > ROHigh) {
      digitalWrite(mPin2, LOW); // motor off
    } else {
    Serial.print("Case 6"); //print AD value
      digitalWrite(mPin1, LOW);
      digitalWrite(mPin2, LOW);
    }
  }
  delay(600); //pause statement
}