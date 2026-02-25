#define ledRed1 2
#define ledYellow1 3
#define ledGreen1 4

#define ledRed2 13
#define ledYellow2 12
#define ledGreen2 11


void setup() {
  pinMode(ledRed1, OUTPUT); //Dioda czerwona
  pinMode(ledYellow1, OUTPUT); //Dioda żółta
  pinMode(ledGreen1, OUTPUT); //Dioda zielona

  pinMode(ledRed2, OUTPUT); //Dioda czerwona
  pinMode(ledYellow2, OUTPUT); //Dioda żółta
  pinMode(ledGreen2, OUTPUT); //Dioda zielona



  digitalWrite(ledRed1, HIGH); //Czerwona
  digitalWrite(ledYellow1, LOW);
  digitalWrite(ledGreen1, LOW);

  digitalWrite(ledRed2, HIGH); //Czerwona
  digitalWrite(ledYellow2, LOW);
  digitalWrite(ledGreen2, LOW);
}
void loop()
{

  digitalWrite(ledRed1, HIGH); //Czerwona
  digitalWrite(ledYellow1, HIGH); //Żółta
  digitalWrite(ledGreen1, LOW); 
	
  delay(1000); //Czekamy 1 sekundę

  digitalWrite(ledRed1, LOW); 
  digitalWrite(ledYellow1, LOW); 
  digitalWrite(ledGreen1, HIGH); //Zielona
	
  delay(3000); //Czekamy 1 sekundę
	
  digitalWrite(ledRed1, LOW); 
  digitalWrite(ledYellow1, HIGH); //Żółta
  digitalWrite(ledGreen1, LOW); 
	
  delay(1000); //Czekamy 1 sekundę
	
  digitalWrite(ledRed1, HIGH); //Czerwona
  digitalWrite(ledYellow1, LOW); 
  digitalWrite(ledGreen1, LOW); 
	
  delay(1000); //Czekamy 1 sekundę

  digitalWrite(ledRed2, HIGH); //Czerwona
  digitalWrite(ledYellow2, HIGH); //Żółta
  digitalWrite(ledGreen2, LOW); 
	
  delay(1000); //Czekamy 1 sekundę

  digitalWrite(ledRed2, LOW);
  digitalWrite(ledYellow2, LOW); 
  digitalWrite(ledGreen2, HIGH); //Zielona

  delay(3000);

  digitalWrite(ledRed2, LOW); 
  digitalWrite(ledYellow2, HIGH); //Żółta
  digitalWrite(ledGreen2, LOW); 
	
  delay(1000); //Czekamy 1 sekundę

  digitalWrite(ledRed2, HIGH); //Czerwona
  digitalWrite(ledYellow2, LOW);
  digitalWrite(ledGreen2, LOW);

  delay(1000); //Czekamy 1 sekundę


}
