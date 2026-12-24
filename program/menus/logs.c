#include "lcd.h"
#include "draw.h"
#include <string.h>

void logsMenu() {
    Paint_DrawString(4, 4, "Logs", &Font20, BACKGROUND_COLOR, BLUE3);

    FILE *logFile;
    logFile = fopen("/home/alec/logs.txt", "r");
    if (!logFile) {
        Paint_DrawString(4, 32, "No logs", &Font12, BACKGROUND_COLOR, FONT_COLOR);
        return;
    };

    char line[100]; // Max line size
    int lineY = 32;

    while (lineY + Font12.Height <= LCD_HEIGHT && fgets(line, sizeof line, logFile)) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n')
            line[len - 1] = '\0';

        Paint_DrawString(4, lineY, line, &Font12, BACKGROUND_COLOR, FONT_COLOR);

        lineY += 15;
    };
    fclose(logFile);
};
