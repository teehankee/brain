// Arduino Brain Library - Brain Serial Test

// Description: Grabs brain data from the serial RX pin and sends CSV out over the TX pin (Half duplex.)
// More info: https://github.com/kitschpatrol/Arduino-Brain-Library
// Author: Eric Mika, 2010 revised in 2014

#include <Brain.h>

// Set up the brain parser, pass it the hardware serial object you want to listen on.
Brain brain(Serial);
const int redPin = 7;
void setup()
{
    // Start the hardware serial.
    Serial.begin(9600);
}

void loop()
{
    // Expect packets about once per second.
    // The .readCSV() function returns a string (well, char*) listing the most recent brain data, in the following format:
    // "signal strength, attention, meditation, delta, theta, low alpha, high alpha, low beta, high beta, low gamma, high gamma"
    if (brain.update())
    {
        Serial.println(brain.readErrors());
        // Print the CSV line, then print values line-by-line underneath.
        // Note: brain.readCSV() returns a (mutable) char* buffer used by the library.
        // We'll copy it locally so tokenizing doesn't mutate the library buffer.
        char csvCopy[128];
        const char *csvSrc = brain.readCSV();
        strncpy(csvCopy, csvSrc, sizeof(csvCopy) - 1);
        csvCopy[sizeof(csvCopy) - 1] = '\0';

        // CSV line (as before)
        Serial.println(csvCopy);

        static const char *kLabels[] = {
            "Signal strength",
            "Attention",
            "Meditation",
            "Delta",
            "Theta",
            "Low alpha",
            "High alpha",
            "Low beta",
            "High beta",
            "Low gamma",
            "High gamma"};
        static const int kLabelCount = (int)(sizeof(kLabels) / sizeof(kLabels[0]));

        // Parse + print each field on its own line.
        // Also check the low-beta threshold.
        char *csv = csvCopy;
        int idx = 0;
        unsigned long lowBetaValue = 0;
        for (char *tok = strtok(csv, ","); tok != NULL; tok = strtok(NULL, ","))
        {
            // Trim leading spaces that follow commas.
            while (*tok == ' ')
            {
                tok++;
            }

            if (idx < kLabelCount)
            {
                Serial.print(kLabels[idx]);
                Serial.print(": ");
            }
            else
            {
                Serial.print("Field ");
                Serial.print(idx);
                Serial.print(": ");
            }
            Serial.println(tok);

            // Low beta is field index 7 in the CSV format.
            if (idx == 7)
            {
                lowBetaValue = strtoul(tok, NULL, 10);
            }
            idx++;
        }

        if (lowBetaValue >= 30000UL)
        {
            Serial.println("High cortisol levels");
            digitalWrite(redPin, HIGH);
        }
        else if (lowBetaValue < 30000UL)
        {
            digitalWrite(redPin, LOW);
        }

        // Separator between packets.
        Serial.println();
    }
}
