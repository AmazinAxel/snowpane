#include "program.h"
#include "lcd.h" // LCD power control
#include <unistd.h> // usleep() for debounce, truncate()
#include <stdbool.h> // Booleans
#include <stdlib.h> // system()

#define DEBOUNCE_US 15000
#define HOLD_MS 500

// True if the button is still held HOLD_MS after this call. Waits for the release edge instead of polling.
static bool buttonHold(UWORD pin) {
    return DEV_Button_WaitRelease(pin, HOLD_MS) == 0;
};

static void waitForRelease(UWORD pin) {
    DEV_Button_WaitRelease(pin, -1);
};

static void handlePress(UWORD pin) {
    if (pin == KEY_PRESS_PIN) { // Toggle screen sleep
        if (isLCDOn) {
            turnOffLCD();
            isLCDOn = false;
        } else {
            turnOnLCD();
            isLCDOn = true;
        };
    } else if (pin == KEY1_PIN) { // Overview
        if (currentMenu != OVERVIEW || buttonHold(KEY1_PIN)) {
            menu(OVERVIEW);
        };
    } else if (pin == KEY2_PIN) { // Logs
        if (currentMenu != LOGS) {
            menu(LOGS);
        };

        if (buttonHold(KEY2_PIN)) { // Hold to wipe logs
            if (truncate("/home/alec/logs.txt", 0) == -1) { };
            menu(LOGS);
        };
    } else if (pin == KEY3_PIN) { // Shutdown
        if (currentMenu != SHUTDOWN) {
            menu(SHUTDOWN);
        };

        if (buttonHold(KEY3_PIN)) { // Hold to power off
            if (system("systemctl poweroff") == -1) { };
        };
    };
};

void buttonHandler() {
    if (DEV_Button_Init() != 0) { // Without button events the loop below would spin at full CPU
        printf("buttonHandler: buttons unavailable, exiting\n");
        exit(1);
    };

    for (;;) {
        int pin = DEV_Button_WaitPress(-1);
        if (pin < 0) { continue; }; // timeout/signal/release edge

        usleep(DEBOUNCE_US);
        if (DEV_Button_Read((UWORD)pin) != 0) { continue; }; // bounce

        handlePress((UWORD)pin);
        waitForRelease((UWORD)pin);
    };
};
