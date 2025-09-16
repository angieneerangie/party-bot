#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

// Hardware pins
const int redLed = 25;
const int greenLed = 26;  
const int blueLed = 27;
const int servoPin = 14;
const int buzzerPin = 23;
const int buzzerPowerPin = 22;
const int pirPin = 32;
const int PIR_VCC_PIN = 33;
const int PIR_GND_PIN = 4;

// Hardware objects
Servo flagServo;
WebServer server(80);

// Musical notes for 8-bit music
#define NOTE_C4  262
#define NOTE_CS4 277
#define NOTE_D4  294
#define NOTE_DS4 311
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_FS4 370
#define NOTE_G4  392
#define NOTE_GS4 415
#define NOTE_A4  440
#define NOTE_AS4 466
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_CS5 554
#define NOTE_D5  587
#define NOTE_DS5 622
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_FS5 740
#define NOTE_G5  784
#define NOTE_GS5 831
#define NOTE_A5  880
#define NOTE_AS5 932
#define NOTE_B5  988
#define NOTE_C6  1047

// Extended 8-bit party song - Super Mario Bros inspired
int partyTheme[] = {
  // Main melody
  NOTE_E5, NOTE_E5, 0, NOTE_E5, 0, NOTE_C5, NOTE_E5, 0, NOTE_G5, 0, 0, 0, NOTE_G4,
  
  // Verse 1
  NOTE_C5, 0, 0, NOTE_G4, 0, 0, NOTE_E4, 0, 0, NOTE_A4, 0, NOTE_B4, 0, NOTE_AS4, NOTE_A4,
  NOTE_G4, NOTE_E5, NOTE_G5, NOTE_A5, 0, NOTE_F5, NOTE_G5, 0, NOTE_E5, 0, NOTE_C5, NOTE_D5, NOTE_B4,
  
  // Verse 2
  NOTE_C5, 0, 0, NOTE_G4, 0, 0, NOTE_E4, 0, 0, NOTE_A4, 0, NOTE_B4, 0, NOTE_AS4, NOTE_A4,
  NOTE_G4, NOTE_E5, NOTE_G5, NOTE_A5, 0, NOTE_F5, NOTE_G5, 0, NOTE_E5, 0, NOTE_C5, NOTE_D5, NOTE_B4,
  
  // Bridge
  NOTE_G5, NOTE_FS5, NOTE_F5, NOTE_DS5, 0, NOTE_E5, 0, NOTE_GS4, NOTE_A4, NOTE_C5, 0, NOTE_A4, NOTE_C5, NOTE_D5,
  NOTE_G5, NOTE_FS5, NOTE_F5, NOTE_DS5, 0, NOTE_E5, 0, NOTE_C6, 0, NOTE_C6, NOTE_C6,
  
  // Finale
  NOTE_DS5, 0, 0, NOTE_D5, 0, 0, NOTE_C5, 0, 0, NOTE_G5, NOTE_G5, NOTE_G5
};

int partyThemeDurations[] = {
  // Main melody
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  
  // Verse 1  
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  6, 6, 6, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  
  // Verse 2
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  6, 6, 6, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  
  // Bridge
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
  
  // Finale
  8, 8, 8, 8, 8, 8, 8, 8, 8, 4, 4, 2
};

const int SONG_LENGTH = 84; // Increased song length

// Alternative songs array
int happyBirthday[] = {
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_F4, NOTE_E4,
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_G4, NOTE_F4,
  NOTE_C4, NOTE_C4, NOTE_C5, NOTE_A4, NOTE_F4, NOTE_E4, NOTE_D4,
  NOTE_AS4, NOTE_AS4, NOTE_A4, NOTE_F4, NOTE_G4, NOTE_F4
};

int happyBirthdayDurations[] = {
  8, 8, 4, 4, 4, 2,
  8, 8, 4, 4, 4, 2,
  8, 8, 4, 4, 4, 4, 2,
  8, 8, 4, 4, 4, 2
};

const int HAPPY_BIRTHDAY_LENGTH = 25;

int tetrisTheme[] = {
  NOTE_E5, NOTE_B4, NOTE_C5, NOTE_D5, NOTE_C5, NOTE_B4, NOTE_A4, NOTE_A4, NOTE_C5, NOTE_E5, NOTE_D5, NOTE_C5,
  NOTE_B4, NOTE_C5, NOTE_D5, NOTE_E5, NOTE_C5, NOTE_A4, NOTE_A4,
  NOTE_D5, NOTE_F5, NOTE_A5, NOTE_G5, NOTE_F5, NOTE_E5, NOTE_C5, NOTE_E5, NOTE_D5, NOTE_C5,
  NOTE_B4, NOTE_B4, NOTE_C5, NOTE_D5, NOTE_E5, NOTE_C5, NOTE_A4, NOTE_A4
};

int tetrisDurations[] = {
  4, 8, 8, 4, 8, 8, 4, 8, 8, 4, 8, 8,
  4, 8, 4, 4, 4, 4, 4,
  4, 8, 4, 8, 8, 4, 8, 4, 8, 8,
  4, 8, 8, 4, 4, 4, 4, 4
};

const int TETRIS_LENGTH = 38;

// Current song selection
int currentSong = 0; // 0 = main theme, 1 = happy birthday, 2 = tetris
int* currentTheme = partyTheme;
int* currentDurations = partyThemeDurations;
int currentSongLength = SONG_LENGTH;

// State variables
int flagAngle = 90;
int waveSpeed = 5;
bool wavingUp = true;
bool musicMode = true;
bool partyMode = false;
int partyIntensity = 0;

// Music playback variables
int currentNoteIndex = 0;
unsigned long noteStartTime = 0;
int currentNoteDuration = 0;
bool isPlayingNote = false;

// PIR variables
bool greetingActive = false;
unsigned long greetingStartTime = 0;
unsigned long greetingServoStart = 0;
int pirLastState = LOW;

// Timing variables
unsigned long lastAnimationUpdate = 0;
unsigned long lastServoUpdate = 0;
unsigned long lastPirCheck = 0;

// Constants
const unsigned long ANIMATION_INTERVAL = 100;
const unsigned long SERVO_INTERVAL = 50;
const unsigned long PIR_CHECK_INTERVAL = 100;
const unsigned long GREETING_DURATION = 4000;

void setup() {
  Serial.begin(115200);
  Serial.println("=== PARTY COMPANION STARTING ===");
  
  // Initialize hardware pins
  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(blueLed, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(buzzerPowerPin, OUTPUT);
  digitalWrite(buzzerPowerPin, HIGH);
  
  // Initialize PIR with proper calibration
  pinMode(PIR_VCC_PIN, OUTPUT);
  pinMode(PIR_GND_PIN, OUTPUT);
  
  Serial.println("Calibrating PIR sensor...");
  Serial.println("Keep area clear for 10 seconds!");
  
  // PIR calibration sequence
  digitalWrite(PIR_VCC_PIN, LOW);
  digitalWrite(PIR_GND_PIN, LOW);
  delay(1000);
  
  digitalWrite(PIR_VCC_PIN, HIGH);
  digitalWrite(PIR_GND_PIN, LOW);
  
  for(int i = 10; i > 0; i--) {
    Serial.print("PIR calibration: ");
    Serial.print(i);
    Serial.println(" seconds remaining");
    delay(1000);
  }
  
  pinMode(pirPin, INPUT);
  pirLastState = digitalRead(pirPin);
  Serial.print("PIR calibration complete. Initial state: ");
  Serial.println(pirLastState ? "HIGH" : "LOW");
  
  // Initialize servo
  flagServo.attach(servoPin);
  flagServo.write(flagAngle);
  
  // Initialize buzzer PWM for ESP32
  ledcAttach(buzzerPin, 2000, 8);
  
  // Test system
  Serial.println("Testing system...");
  testSystem();
  
  // Start WiFi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP("PartyCompanion", "party123");
  
  setupWebServer();
  
  Serial.println("=== PARTY COMPANION READY ===");
  Serial.print("WiFi: PartyCompanion | Password: party123 | IP: ");
  Serial.println(WiFi.softAPIP());
  Serial.println("Music is playing continuously!");
  Serial.println("Wave your hand near the PIR sensor to trigger greeting mode!");
  
  // Initial LED state
  analogWrite(redLed, 10);
  analogWrite(greenLed, 10);
  analogWrite(blueLed, 10);
  
  Serial.println("Starting background music...");
}

void loop() {
  server.handleClient();
  
  unsigned long currentTime = millis();
  
  // Handle music playback
  if (musicMode) {
    handleMusic();
  }
  
  // Check PIR sensor
  if (currentTime - lastPirCheck >= PIR_CHECK_INTERVAL) {
    checkPIR();
    lastPirCheck = currentTime;
  }
  
  // Update animations
  if (currentTime - lastAnimationUpdate >= ANIMATION_INTERVAL) {
    updateLEDs();
    lastAnimationUpdate = currentTime;
  }
  
  // Update servo
  if (currentTime - lastServoUpdate >= SERVO_INTERVAL) {
    updateServo();
    lastServoUpdate = currentTime;
  }
  
  // Handle greeting timeout
  if (greetingActive && currentTime - greetingStartTime > GREETING_DURATION) {
    Serial.println("Greeting finished, returning to normal mode");
    greetingActive = false;
    partyMode = false;
  }
}

void testSystem() {
  Serial.println("System test starting...");
  
  // Test LEDs
  Serial.println("Testing LEDs...");
  analogWrite(redLed, 255);
  delay(300);
  analogWrite(redLed, 0);
  analogWrite(greenLed, 255);
  delay(300);
  analogWrite(greenLed, 0);
  analogWrite(blueLed, 255);
  delay(300);
  analogWrite(blueLed, 0);
  
  // Test buzzer
  Serial.println("Testing buzzer...");
  ledcWriteTone(buzzerPin, 440);
  delay(300);
  ledcWrite(buzzerPin, 0);
  delay(100);
  
  // Test servo
  Serial.println("Testing servo...");
  flagServo.write(45);
  delay(500);
  flagServo.write(135);
  delay(500);
  flagServo.write(90);
  
  Serial.println("System test complete!");
}

void switchSong(int songNumber) {
  switch(songNumber) {
    case 0: // Main theme
      currentTheme = partyTheme;
      currentDurations = partyThemeDurations;
      currentSongLength = SONG_LENGTH;
      Serial.println("Switched to: Main Party Theme");
      break;
    case 1: // Happy Birthday
      currentTheme = happyBirthday;
      currentDurations = happyBirthdayDurations;
      currentSongLength = HAPPY_BIRTHDAY_LENGTH;
      Serial.println("Switched to: Happy Birthday");
      break;
    case 2: // Tetris
      currentTheme = tetrisTheme;
      currentDurations = tetrisDurations;
      currentSongLength = TETRIS_LENGTH;
      Serial.println("Switched to: Tetris Theme");
      break;
    default:
      songNumber = 0;
      currentTheme = partyTheme;
      currentDurations = partyThemeDurations;
      currentSongLength = SONG_LENGTH;
      break;
  }
  currentSong = songNumber;
  currentNoteIndex = 0;
  isPlayingNote = false;
}

void handleMusic() {
  unsigned long currentTime = millis();
  
  if (!isPlayingNote) {
    // Start next note
    if (currentNoteIndex < currentSongLength) {
      // Handle rest notes (0 frequency)
      if (currentTheme[currentNoteIndex] == 0) {
        currentNoteDuration = 1000 / currentDurations[currentNoteIndex];
        ledcWrite(buzzerPin, 0); // Silence
      } else {
        currentNoteDuration = 1000 / currentDurations[currentNoteIndex];
        ledcWriteTone(buzzerPin, currentTheme[currentNoteIndex]);
        
        // Sync LEDs with note SOLO se non in greeting mode
        if (!greetingActive) {
          syncLEDsWithNote(currentTheme[currentNoteIndex]);
        }
      }
      
      noteStartTime = currentTime;
      isPlayingNote = true;
      
    } else {
      // Song finished, switch to next song
      Serial.println("Song finished, switching to next...");
      switchSong((currentSong + 1) % 3); // Cycle through all 3 songs
    }
  } else {
    // Check if current note should end
    if (currentTime - noteStartTime >= currentNoteDuration) {
      ledcWrite(buzzerPin, 0);
      isPlayingNote = false;
      currentNoteIndex++;
      delay(50);
    }
  }
}

void syncLEDsWithNote(int frequency) {
  // Enhanced LED sync with better color mapping
  if (frequency == 0) {
    // Rest note - dim all LEDs
    analogWrite(redLed, 10);
    analogWrite(greenLed, 10);
    analogWrite(blueLed, 10);
    return;
  }
  
  // Map frequency to colors with better range
  int red = map(frequency, 200, 900, 30, 255);
  int green = map(frequency, 200, 900, 255, 30);
  int blue = map(frequency, 200, 900, 100, 255);
  
  // Add some variation based on note position
  float variation = sin(millis() * 0.01) * 30;
  red = constrain(red + variation, 0, 255);
  green = constrain(green + variation, 0, 255);
  blue = constrain(blue + variation, 0, 255);
  
  analogWrite(redLed, red);
  analogWrite(greenLed, green);
  analogWrite(blueLed, blue);
}

void checkPIR() {
  int pirState = digitalRead(pirPin);
  
  // Debug every 3 seconds
  static unsigned long lastDebug = 0;
  if (millis() - lastDebug > 3000) {
    Serial.print("PIR: ");
    Serial.print(pirState ? "MOTION" : "CLEAR");
    Serial.print(" | Greeting: ");
    Serial.println(greetingActive ? "ACTIVE" : "READY");
    lastDebug = millis();
  }
  
  // Since PIR stays HIGH when motion detected, trigger on HIGH state
  // but prevent too frequent triggers
  if (pirState == HIGH && !greetingActive) {
    static unsigned long lastTrigger = 0;
    
    // Trigger every 10 seconds maximum when motion detected
    if (millis() - lastTrigger > 10000) {
      Serial.println("=== MOVEMENT DETECTED! Triggering greeting ===");
      triggerPartyMode();
      lastTrigger = millis();
    }
  }
  
  pirLastState = pirState;
}

void triggerPartyMode() {
  greetingActive = true;
  greetingStartTime = millis();
  greetingServoStart = millis();
  partyMode = true;
  
  Serial.println("PARTY MODE ACTIVATED!");
  Serial.println("Special greeting sequence starting!");
  
  playGreetingFlash();
}

void playGreetingFlash() {
  Serial.println("Playing greeting flash...");
  
  // Enhanced greeting flash with sound
  for(int i = 0; i < 3; i++) {
    // Flash with different colors
    analogWrite(redLed, 255);
    analogWrite(greenLed, 255);
    analogWrite(blueLed, 255);
    ledcWriteTone(buzzerPin, 800 + i * 200);
    delay(100);
    
    analogWrite(redLed, 0);
    analogWrite(greenLed, 0);
    analogWrite(blueLed, 0);
    ledcWrite(buzzerPin, 0);
    delay(100);
  }
}

void updateLEDs() {
  if (greetingActive) {
    // Enhanced greeting animation
    unsigned long elapsed = millis() - greetingStartTime;
    float pulse = sin(elapsed * 0.01) * 0.5 + 0.5;
    float colorShift = sin(elapsed * 0.005) * 0.5 + 0.5;
    
    analogWrite(redLed, 255 * pulse);
    analogWrite(greenLed, 150 * colorShift);
    analogWrite(blueLed, 200 * (1 - colorShift));
  } else if (partyMode) {
    partyAnimation();
  } else {
    // Normal mode - LEDs controlled by syncLEDsWithNote
    if (!isPlayingNote) {
      standbyAnimation();
    }
  }
}

void partyAnimation() {
  if (partyIntensity < 255) partyIntensity += 3;
  
  float pulse1 = (sin(millis() * 0.012) + 1) / 2;
  float pulse2 = (sin(millis() * 0.008) + 1) / 2;
  float pulse3 = (sin(millis() * 0.015) + 1) / 2;
  
  analogWrite(redLed, partyIntensity * pulse1);
  analogWrite(greenLed, partyIntensity * pulse2);
  analogWrite(blueLed, partyIntensity * pulse3);
}

void standbyAnimation() {
  float breath = (sin(millis() * 0.003) + 1) / 2;
  analogWrite(redLed, 15 + breath * 40);
  analogWrite(greenLed, 20 + breath * 60);
  analogWrite(blueLed, 25 + breath * 80);
}

void updateServo() {
  if (greetingActive) {
    // Enhanced greeting servo animation
    unsigned long elapsed = millis() - greetingServoStart;
    
    if (elapsed < 3000) {
      float wave = sin(elapsed * 0.01) * 60 + 90;
      flagServo.write(constrain(wave, 30, 150));
    } else {
      flagServo.write(90);
    }
  } else if (partyMode) {
    // Enhanced party servo movement
    waveSpeed = 8;
    if (wavingUp) {
      flagAngle += waveSpeed;
      if (flagAngle >= 150) wavingUp = false;
    } else {
      flagAngle -= waveSpeed;
      if (flagAngle <= 30) wavingUp = true;
    }
    flagServo.write(constrain(flagAngle, 0, 180));
  } else {
    // Enhanced normal movement synchronized with music
    float musicSync = sin(millis() * 0.004) * 25;
    float microMovement = sin(millis() * 0.02) * 5;
    flagAngle = 90 + musicSync + microMovement;
    flagServo.write(constrain(flagAngle, 0, 180));
  }
}

void setupWebServer() {
  server.on("/", []() {
    String html = createWebInterface();
    server.send(200, "text/html", html);
  });
  
  server.on("/music_start", []() {
    Serial.println("Web command: Start music");
    musicMode = true;
    currentNoteIndex = 0;
    isPlayingNote = false;
    server.send(200, "text/plain", "Music started!");
  });
  
  server.on("/music_stop", []() {
    Serial.println("Web command: Stop music");
    musicMode = false;
    partyMode = false;
    greetingActive = false;
    isPlayingNote = false;
    currentNoteIndex = 0;
    ledcWrite(buzzerPin, 0);
    server.send(200, "text/plain", "Music stopped!");
  });
  
  server.on("/switch_song", []() {
    int newSong = (currentSong + 1) % 3;
    switchSong(newSong);
    String response = "Switched to song " + String(newSong + 1) + "/3";
    server.send(200, "text/plain", response);
  });
  
  server.on("/test_pir", []() {
    Serial.println("Web command: Test PIR");
    int pirState = digitalRead(pirPin);
    String response = "PIR Test - Current state: " + String(pirState ? "HIGH (Motion)" : "LOW (No motion)");
    response += " | VCC Pin " + String(PIR_VCC_PIN) + ": " + String(digitalRead(PIR_VCC_PIN) ? "HIGH" : "LOW");
    response += " | GND Pin " + String(PIR_GND_PIN) + ": " + String(digitalRead(PIR_GND_PIN) ? "HIGH" : "LOW");
    Serial.println(response);
    server.send(200, "text/plain", response);
  });
  
  server.on("/trigger_greeting", []() {
    Serial.println("Web command: Manual greeting trigger");
    triggerPartyMode();
    server.send(200, "text/plain", "Greeting triggered manually!");
  });
  
  server.on("/status", []() {
    String songNames[] = {"Main Theme", "Happy Birthday", "Tetris"};
    String status = "Music:" + String(musicMode ? "ON" : "OFF") + 
                   " | Song:" + songNames[currentSong] +
                   " | Party:" + String(partyMode ? "ON" : "OFF") + 
                   " | Greeting:" + String(greetingActive ? "ACTIVE" : "OFF") +
                   " | Note:" + String(currentNoteIndex + 1) + "/" + String(currentSongLength) +
                   " | PIR:" + String(digitalRead(pirPin) ? "HIGH" : "LOW");
    server.send(200, "text/plain", status);
  });
  
  server.begin();
  Serial.println("Web server started");
}

String createWebInterface() {
  String html = "";
  
  html += "<!DOCTYPE html><html><head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<title>Party Companion Control</title>";
  
  html += "<style>";
  html += "body { font-family: Arial, sans-serif; background: linear-gradient(45deg, #ff6b6b, #4ecdc4, #45b7d1, #96ceb4); background-size: 400% 400%; animation: gradientShift 3s ease infinite; margin: 0; padding: 20px; color: white; }";
  html += "@keyframes gradientShift { 0%, 100% { background-position: 0% 50%; } 50% { background-position: 100% 50%; } }";
  html += ".container { max-width: 400px; margin: 0 auto; background: rgba(0,0,0,0.7); padding: 20px; border-radius: 20px; backdrop-filter: blur(10px); }";
  html += "h1 { text-align: center; margin-bottom: 30px; font-size: 24px; }";
  html += ".control-group { margin: 20px 0; padding: 15px; background: rgba(255,255,255,0.1); border-radius: 10px; }";
  html += "button { width: 100%; padding: 15px; font-size: 16px; border: none; border-radius: 10px; cursor: pointer; margin: 10px 0; font-weight: bold; transition: all 0.3s; }";
  html += ".start-btn { background: #4CAF50; color: white; }";
  html += ".stop-btn { background: #f44336; color: white; }";
  html += ".test-btn { background: #ff9800; color: white; }";
  html += ".trigger-btn { background: #9c27b0; color: white; }";
  html += ".song-btn { background: #2196F3; color: white; }";
  html += "button:hover { transform: scale(1.05); box-shadow: 0 5px 15px rgba(0,0,0,0.3); }";
  html += ".status { text-align: center; font-size: 14px; margin: 10px 0; background: rgba(255,255,255,0.2); padding: 15px; border-radius: 5px; font-family: monospace; }";
  html += ".info { font-size: 14px; text-align: center; margin: 20px 0; opacity: 0.8; }";
  html += "</style>";
  html += "</head>";
  
  html += "<body><div class='container'>";
  html += "<h1>Party Companion</h1>";
  
  html += "<div class='control-group'>";
  html += "<h3>Music Control</h3>";
  html += "<button class='start-btn' onclick='startMusic()'>START PARTY MUSIC</button>";
  html += "<button class='stop-btn' onclick='stopMusic()'>STOP MUSIC</button>";
  html += "<button class='song-btn' onclick='switchSong()'>SWITCH SONG</button>";
  html += "</div>";
  
  html += "<div class='control-group'>";
  html += "<h3>PIR Testing</h3>";
  html += "<button class='test-btn' onclick='testPIR()'>TEST PIR SENSOR</button>";
  html += "<button class='trigger-btn' onclick='triggerGreeting()'>MANUAL GREETING</button>";
  html += "</div>";
  
  html += "<div class='info'>";
  html += "Songs: Main Theme, Happy Birthday, Tetris, Party Dance<br>";
  html += "Wave your hand near the PIR sensor to trigger party mode!";
  html += "</div>";
  
  html += "<div class='status' id='status'>Ready for party!</div>";
  html += "</div>";
  
  html += "<script>";
  html += "function startMusic() { fetch('/music_start').then(response => response.text()).then(data => updateStatus(data)); }";
  html += "function stopMusic() { fetch('/music_stop').then(response => response.text()).then(data => updateStatus(data)); }";
  html += "function switchSong() { fetch('/switch_song').then(response => response.text()).then(data => updateStatus(data)); }";
  html += "function testPIR() { fetch('/test_pir').then(response => response.text()).then(data => updateStatus(data)); }";
  html += "function triggerGreeting() { fetch('/trigger_greeting').then(response => response.text()).then(data => updateStatus(data)); }";
  html += "function updateStatus(message) { document.getElementById('status').textContent = message; }";
  html += "setInterval(function() { fetch('/status').then(response => response.text()).then(data => { document.getElementById('status').textContent = data; }); }, 2000);";
  html += "</script>";
  
  html += "</body></html>";
  
  return html;
}
