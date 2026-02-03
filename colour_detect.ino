// TCS3200 Pins
#define S0 3
#define S1 4
#define S2 5
#define S3 6
#define OUT 2
// Variables for storing RGB values
int redValue = 0;
int greenValue = 0;
int blueValue = 0;
void setup() {
// Start serial communication
Serial.begin(9600);
// Set pins as OUTPUT for control signals
pinMode(S0, OUTPUT);
pinMode(S1, OUTPUT);
pinMode(S2, OUTPUT);
pinMode(S3, OUTPUT);
// Set OUT pin as input
pinMode(OUT, INPUT);
// Set frequency scaling to 100% for maximum output from the TCS3200
digitalWrite(S0, HIGH);
digitalWrite(S1, HIGH);
}
void loop() {
// Read the color values (Red, Green, and Blue) from the sensor
redValue = readColor(LOW, LOW); // Read Red value
greenValue = readColor(HIGH, HIGH); // Read Green value
blueValue = readColor(LOW, HIGH); // Read Blue value
// Print RGB values to Serial Monitor
Serial.print(&quot;Red: &quot;);
Serial.print(redValue);
Serial.print(&quot; Green: &quot;);
Serial.print(greenValue);
Serial.print(&quot; Blue: &quot;);
Serial.println(blueValue);
// Optional: Color detection logic to print detected color
detectColor(redValue, greenValue, blueValue);
delay(500); // Delay to make output readable

}
// Function to read the sensor values
int readColor(int S2State, int S3State) {
// Set S2 and S3 to select the color filter (Red, Green, or Blue)
digitalWrite(S2, S2State);
digitalWrite(S3, S3State);
// Read the frequency output from the OUT pin
long duration = pulseIn(OUT, LOW);
return duration;
}
// Function to detect the color based on RGB values
void detectColor(int red, int green, int blue) {
if (red &gt; green &amp;&amp; red &gt; blue) {
Serial.println(&quot;Color detected: Red&quot;);
} else if (green &gt; red &amp;&amp; green &gt; blue) {
Serial.println(&quot;Color detected: Green&quot;);
} else if (blue &gt; red &amp;&amp; blue &gt; green) {
Serial.println(&quot;Color detected: Blue&quot;);
} else {
Serial.println(&quot;Color detected: Unknown&quot;);
}
}