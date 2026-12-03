int i;
int potPin[4]={A0,A1,A2,A3};
unsigned long wait=3000;
// Previous Millis
long PVM=0;
int AnalogVal;
bool debug=1;
int Police;
void setup() {
  Serial.begin(115200);
  Serial.print("Booting UP");
  
  //Set Mode to OUTPUT for 1 to 8
  for (i=1;i<=8;i++){
    pinMode(i,OUTPUT);
    Serial.print(".");
  }
  for(i=9;i<=13;i++){
    pinMode(i,INPUT_PULLUP);
    Serial.print(".");
  }
  pinMode(0,INPUT_PULLUP);
  Serial.println(".");
}

void loop() {
  int j;
// Write To OutPut
    //if(debug) Serial.print("J=");
    if(debug) Serial.print(j);
    

    if(debug) Serial.print(",");
    if(debug) Serial.print(Police);
    // Read Police Key State 
    policeStatusRead();
    

    //Select Allow Way with Police Key State
    switch (Police){
      case 1:
      // State I 
       j=0;
       setLight(j);
       break;
      case 2:
      // State II
       j=1;
       setLight(j);
       break;
       case 3:
       // State III
       j=2;
       setLight(j);
       break;
       case 4:
       // State IV
       j=3;
       setLight(j);
       break;
       case 5:
       // State Auto4
        if(j>4) j=0;
       //Read Analog value
        wait=map(analogRead(potPin[j]),0,1023,10000,300000);
        if(debug) Serial.print(",");
        if(debug) Serial.print(AnalogVal);
        if(debug) Serial.print(",");
        if(debug) Serial.println(wait);
        if((millis()-PVM)>=wait){
          if(j<3) j++;
          else j=0;
          PVM=millis();
          setLight(j);
        }
       break;
       case 6:
       // State Auto2
       if(j<4) j=4;
       //Read Analog value
        wait=map(analogRead(potPin[j-4]),0,1023,10000,300000);
        if(debug) Serial.print(",");
        if(debug) Serial.print(AnalogVal);
        if(debug) Serial.print(",");
        if(debug) Serial.println(wait);
        if((millis()-PVM)>=wait){
          if(j==4)j=5;
          else j=4;
          PVM=millis();
          setLight(j);
        }
       break;
    }

  
}
void setLight(int CrosState) {
  bool state[6][4]={{1,0,0,0},
                    {0,1,0,0},
                    {0,0,1,0},
                    {0,0,0,1},
                    {1,0,1,0},
                    {0,1,0,1}};
  int pinMap[]={5,6,7,8};
  for(i=0;i<4;i++){
    digitalWrite(pinMap[i],state[CrosState][i]);
    if(debug) Serial.print(",");
    if(debug) Serial.print(state[CrosState][i]);
  }
}
void policeStatusRead() {
  int I=9;
  int II=10;
  int III=11;
  int IV=12;
  int Auto4=13;
  int Auto2=0;
  if(!digitalRead(Auto4)) Police=5;
    else if(!digitalRead(Auto2)) Police=6;
    else if(!digitalRead(I)) Police=1;
    else if(!digitalRead(II)) Police=2;
    else if(!digitalRead(III)) Police=3;
    else if(!digitalRead(IV)) Police=4;
}
void CenterialCommandRead(){
  char command;
  if(Serial.available()>0){
    command=Serial.read();
    switch(command){
      case 'n':
      Police=1;
      Serial.println("North Commited");
      break;
      case 'e':
      case 'E':
      Police=2;
      Serial.println("East Commited");
      break;
      case 's':
      case 'S':
      Police=3;
      Serial.println("South Commited");
      break;
      case 'w':
      case 'W':
      Police=4;
      Serial.println("West Commited");
      break;
      case 'a':
      case 'A':
      if(Serial.available()>0){
        command=Serial.read();
        if(command=='4') Police=5;
        else if(command=='2') Police=6;
        else Serial.println("Invalid Input");
      }else{
        Serial.println("Invalid Input");
      }
      default:
      Serial.println("Invalid Input");
    }
  }
}