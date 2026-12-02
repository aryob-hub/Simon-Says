
#include <math.h>

// pin settings
const int rightLED = 9;
const int leftLED = 8;
const int buttonL = 2;
const int buttonR = 3;
const int piezo = 13;

// game settings
const int maxLevel = 100;
const int minFlashTime = 100;
const int debounceTime = 30; //smoothen high/low transition
const unsigned long responseTime = 10000;
const double decay = 0.857696; // constant decay

// play a note function
void playNote(int frequency, int duration) {
    tone(piezo, frequency, duration);
    delay(duration + 50);
}


// introduction and win
void startSound(int finalDuration) {
    playNote(523, 150);
    playNote(659, 150);
    playNote(784, 150);
    playNote(1047, finalDuration);
}


// success tune
void successSound() {
    playNote(784, 100);
    playNote(1047, 200);
}


// game over tune
void gameOverSound() {
    playNote(150, 500);
    playNote(523, 200);
    playNote(392, 200);
    playNote(262, 500);
}


// flash Sequence for the LED's and console display
void flashSequence(int storage[], int length, int level) {

    // decrease flash duration exponentially
    int duration = round(1000 * pow(decay, level - 1));

    // limit minimum flash duration
    if (duration < minFlashTime) {
        duration = minFlashTime;
    }
    // console documentation:
    Serial.print("Flash duration: ");
    Serial.println(duration);
    Serial.print("Sequence: ");
  
    // main loop to display sequence/flash LED's
    for (int i = 0; i < length; i++) {

    Serial.print(storage[i]);
    Serial.print(" ");

    int led;

    // pick right LED
    if (storage[i] == 1) {
        led = leftLED;
    }
    else {
        led = rightLED;
    }

    // turn LED on
    digitalWrite(led, HIGH);
    delay(duration);

    // turn LED off
    digitalWrite(led, LOW);
    delay(duration);
    }
  
    Serial.println();
}


bool buttonsReleased() {
    return digitalRead(buttonL) == HIGH &&
           digitalRead(buttonR) == HIGH;
}

int readButton() {
    unsigned long start = millis();
    // wait for both buttons to be released
    while (millis() - start < responseTime) {
        if (buttonsReleased()) {
            delay(debounceTime);
            if (buttonsReleased()) {
                break;
            }
        }
    }
    // wait for player input
    while (millis() - start < responseTime) {
        if (!buttonsReleased()) {
            delay(debounceTime);
            // check for timeout
            if (millis() - start >= responseTime) {
                return -1;
            }
            bool left = digitalRead(buttonL) == LOW;
            bool right = digitalRead(buttonR) == LOW;
            // reject simultaneous presses
            if (left && right) {
                return -2;
            }
            // ignore unstable inputs
            if (!left && !right) {
                continue;
            }
            int led;
            int frequency;
            int result;
            // determine which button was pressed
            if (left) {
                led = leftLED;
                frequency = 800;
                result = 1;
            }
            else {
                led = rightLED;
                frequency = 1200;
                result = 0;
            }
            // LED and sound feedback
            digitalWrite(led, HIGH);
            tone(piezo, frequency, 100);
            delay(100);
            digitalWrite(led, LOW);
            return result;
        }
    }
    // timeout/no valid input
    return -1;
}


// compare player input with computer sequence
bool readSequence(int storage[], int length) {

    for (int i = 0; i < length; i++) {

        int input = readButton();

        if (input == -1) {
            Serial.println("INPUT TIMEOUT");
            return false;
        }

        if (input == -2) {
            Serial.println("INVALID INPUT");
            return false;
        }

        Serial.print("Player: ");
        Serial.println(input);

        // check for incorrect input
        if (input != storage[i]) {
            Serial.println("WRONG BUTTON");
            return false;
        }
    }

    return true;
}


void setup() {

    pinMode(leftLED, OUTPUT);
    pinMode(rightLED, OUTPUT);
    pinMode(buttonL, INPUT_PULLUP);
    pinMode(buttonR, INPUT_PULLUP);
    pinMode(piezo, OUTPUT);

    digitalWrite(leftLED, LOW);
    digitalWrite(rightLED, LOW);

    Serial.begin(9600);

    // initialize random seed
    randomSeed(analogRead(A0));
}


// main game loop
void loop() {
    int storage[maxLevel + 2];
    Serial.println("NEW GAME");
    startSound(300);
    for (int level = 1; level <= maxLevel; level++) {
        // start with 3 flashes
        int length = level + 2;
        Serial.println();
        Serial.print("LEVEL: ");
        Serial.println(level);
        // generate a new random sequence
        for (int i = 0; i < length; i++) {
            storage[i] = random(0, 2);
        }
        delay(1000);
        flashSequence(storage, length, level);
        Serial.println("PLAYER TURN");
        // end game if player makes a mistake
        if (!readSequence(storage, length)) {
            gameOverSound();
            Serial.println("GAME OVER");
            Serial.print("Levels completed: ");
            Serial.println(level - 1);
            break;
        }
        successSound();
        Serial.println("CORRECT");
        // check for win
        if (level == maxLevel) {
            startSound(600);
            Serial.println("PLAYER WIN");
        }
    }
    // reset
    digitalWrite(leftLED, LOW);
    digitalWrite(rightLED, LOW);
    noTone(piezo);
    delay(3000);
}
