#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "ssd1306.h"
#include <cstdio>
#include <cmath>

int main() {
    //Components
    const uint BUTTONBL = 0;
    const uint BUTTONBR = 1;
    const uint BUTTONTL = 3;
    const uint BUTTONTR = 4;
    const uint SWBLB = 5;
    const uint SWBLA = 6;
    const uint SWTLB = 7;
    const uint SWTLA = 10;
    const uint SDA = 8;
    const uint SCL = 9;
    const uint SWTRA = 12;
    const uint SWTRB = 13;
    const uint SWBRA = 14;
    const uint SWBRB = 15;

    const uint8_t OLED_ADDR = 0x3C;

    //Debounce
    const uint DEBOUNCE = 30;
    int lastReading1 = 1;
    int buttonState1 = 1;
    uint64_t lastChange1 = 0;
    int lastReading2 = 1;
    int buttonState2 = 1;
    uint64_t lastChange2 = 0;
    int lastReading3 = 1;
    int buttonState3 = 1;
    uint64_t lastChange3 = 0;
    int lastReading4 = 1;
    int buttonState4 = 1;
    uint64_t lastChange4 = 0;

    //Morse
    uint64_t lastConfirmedPress1 = 0;
    uint64_t lastConfirmedRelease1 = 0;
    uint64_t lastConfirmedPress2 = 0;
    uint64_t lastConfirmedRelease2 = 0;
    int morse[5]; 
    int morsePause = 250;
    int morseValue = 0;

    uint64_t lastConfirmedPress3 = 0;
    uint64_t lastConfirmedRelease3 = 0;
    bool endParenthesis = false;

    //Variables
    enum TokenType {NUMBER, ADD, SUBTRACT, MULTIPLY, DIVIDE, POWER, ROOT, DECIMAL, PARENTHESIS, SIN, COS, TAN, LOG, Pi, X, FACTORIAL, ANS};
    struct Token {TokenType type; double value;};
    Token expr[99];
    int exprValue = 0;

    Token sacrificeExpr[99];
    int sacrificeExprValue = 0;

    Token graphExpr[99];
    int graphExprValue = 0;

    double answer = 0;
    bool showAnswer = false;

    bool graph = false;

    int parenthesisThickness = 0;

    const double PI = 3.14159265;
    double radians = 0.0;

    bool checkMorse = false;
    char text[20];
    bool displayChange = true;
    int a = 0;
    int b = 0;
    int c = 0;
    int d = 0;
    int lastA = 0;
    int lastB = 0;
    int lastC = 0;
    int lastD = 0;
    bool aChange = false;
    bool bChange = false;
    bool cChange = false;
    bool dChange = false;
    bool execute = false;

    gpio_init(BUTTONBR);
    gpio_init(BUTTONBL);
    gpio_init(BUTTONTL);
    gpio_init(BUTTONTR);
    gpio_init(SWBLB);
    gpio_init(SWBLA);
    gpio_init(SWTLB);
    gpio_init(SWTLA);
    gpio_init(SWTRA);
    gpio_init(SWTRB);
    gpio_init(SWBRA);
    gpio_init(SWBRB);
    
    i2c_init(i2c0, 100000);
    
    gpio_set_function(SDA, GPIO_FUNC_I2C);
    gpio_set_function(SCL, GPIO_FUNC_I2C);

    gpio_set_dir(BUTTONBL, GPIO_IN);
    gpio_set_dir(BUTTONBR, GPIO_IN);
    gpio_set_dir(BUTTONTL, GPIO_IN);
    gpio_set_dir(BUTTONTR, GPIO_IN);
    gpio_set_dir(SWBLA, GPIO_IN);
    gpio_set_dir(SWBLB, GPIO_IN);
    gpio_set_dir(SWTLA, GPIO_IN);
    gpio_set_dir(SWTLB, GPIO_IN);
    gpio_set_dir(SWTRA, GPIO_IN);
    gpio_set_dir(SWTRB, GPIO_IN);
    gpio_set_dir(SWBRA, GPIO_IN);
    gpio_set_dir(SWBRB, GPIO_IN);

    gpio_pull_up(BUTTONTL);
    gpio_pull_up(BUTTONTR);
    gpio_pull_up(BUTTONBL);
    gpio_pull_up(BUTTONBR);
    gpio_pull_up(SWTLA);
    gpio_pull_up(SWTLB);
    gpio_pull_up(SWTRA);
    gpio_pull_up(SWTRB);
    gpio_pull_up(SWBLA);
    gpio_pull_up(SWBLB);
    gpio_pull_up(SWBRA);
    gpio_pull_up(SWBRB);
    gpio_pull_up(SCL);
    gpio_pull_up(SDA);

    ssd1306_init(i2c0, OLED_ADDR);

    a = gpio_get(SWTLA);
    b = gpio_get(SWTRA);
    c = gpio_get(SWBLA);
    d = gpio_get(SWBRA);
    lastA = a;
    lastB = b;
    lastC = c;
    lastD = d;

    while (true) {

        //Switch Inputs
        a = gpio_get(SWTLA);
        if (lastA != a) {
            aChange = true;
            bChange = false;
            cChange = false;
            dChange = false;
            if (a == 0) {
                a = 0;
            }
            else {
                a = 1;
            }
        }
        lastA = a;

        b = gpio_get(SWTRA);
        if (lastB != b) {
            bChange = true;
            dChange = false;
            if (b == 0) {
                b = 0;
            }
            else {
                b = 1;
            }
        }
        lastB = b;

        c = gpio_get(SWBLA);
        if (lastC != c) {
            cChange = true;
            dChange = false;
            aChange = false;
            bChange = false;
            if (c == 0) {
                c = 0;
            }
            else {
                c = 1;
            }
        }
        lastC = c;

        d = gpio_get(SWBRA);
        if (lastD != d) {
            dChange = true;
            bChange = false;
            if (d == 0) {
                d = 0;
            }
            else{ 
                d = 1;
            }
        }
        lastD = d;

        // Button Inputs
        
        //Number Input: Morse Code
        int reading1 = gpio_get(BUTTONTL);
        if (reading1 != lastReading1) {
            lastChange1 = time_us_64() / 1000;
        }
        if (time_us_64() / 1000 - lastChange1 > DEBOUNCE && reading1 != buttonState1) {
            buttonState1 = reading1;
            if (buttonState1 == 0) {
                lastConfirmedPress1 = time_us_64() / 1000;
            }
            if (buttonState1 == 1 && morseValue < 5) {
                lastConfirmedRelease1 = time_us_64() / 1000;
                if (lastConfirmedRelease1 - lastConfirmedPress1 > morsePause) {
                    morse[morseValue] = 1;
                }
                else {
                    morse[morseValue] = 0;
                }
                morseValue += 1;
                displayChange = true;
            }
        }
        lastReading1 = reading1;

        //Operation Input
        int reading2 = gpio_get(BUTTONTR);
        if (reading2 != lastReading2) {
            lastChange2 = time_us_64() / 1000;
        }
        if (time_us_64() / 1000 - lastChange2 > DEBOUNCE && reading2 != buttonState2) {
            buttonState2 = reading2;
            if (buttonState2 == 0) {
                if (aChange == true) {
                    if (a == 0) {
                        if (bChange == true) {
                            if (b == 0) {
                                expr[exprValue].type = ADD;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                            else {
                                expr[exprValue].type = MULTIPLY;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                        }
                        if (dChange == true) {
                            if (d == 0) {
                                expr[exprValue].type = SUBTRACT;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                            else {
                                expr[exprValue].type = DIVIDE;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                        }
                    }
                    else {
                        if (bChange == true) {
                            if (b == 0) {
                                expr[exprValue].type = POWER;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                            else {
                                expr[exprValue].type = ROOT;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                        }
                        if (dChange == true) {
                            if (d == 0) {
                                expr[exprValue].type = DECIMAL;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                            else {
                                lastConfirmedPress3 = time_us_64() / 1000;
                                endParenthesis = true;
                            }
                        }
                    }
                }
                if (cChange == true) {
                    if (c == 0) {
                        if (bChange == true) {
                            if (b == 0) {
                                expr[exprValue].type = LOG;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                            else {
                                expr[exprValue].type = SIN;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                        }
                        if (dChange == true) {
                            if (d == 0) {
                                expr[exprValue].type = COS;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                            else {
                                expr[exprValue].type = TAN;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                        }
                    }
                    else {
                        if (bChange == true) {
                            if (b == 0) {
                                expr[exprValue].type = X;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                            else {
                                expr[exprValue].type = Pi;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                        }
                        if (dChange == true) {
                            if (d == 0) {
                                expr[exprValue].type = FACTORIAL;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                            else {
                                expr[exprValue].type = ANS;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                            }
                        }
                    }
                }
            }
            if (buttonState2 == 1 && endParenthesis == true) {
                lastConfirmedRelease3 = time_us_64() / 1000;
                if (lastConfirmedRelease3 - lastConfirmedPress3 > morsePause) {
                    expr[exprValue].type = PARENTHESIS;
                    expr[exprValue].value = 1.0;
                    exprValue += 1;
                    displayChange = true;
                    endParenthesis = false;
                }
                else {
                    expr[exprValue].type = PARENTHESIS;
                    expr[exprValue].value = 0.0;
                    exprValue += 1;
                    displayChange = true;
                    endParenthesis = false;
                }
            }
        }
        lastReading2 = reading2;

        //Execution
        int reading3 = gpio_get(BUTTONBL);
        if (reading3 != lastReading3) {
            lastChange3 = time_us_64() / 1000;
        }
        if (time_us_64() / 1000 - lastChange3 > DEBOUNCE && reading3 != buttonState3) {
            buttonState3 = reading3;
            if (buttonState3 == 0) {
                execute = true;
                displayChange = true;
            } 
        }
        lastReading3 = reading3;

        //Clearing
        int reading4 = gpio_get(BUTTONBR);
        if (reading4 != lastReading4) {
            lastChange4 = time_us_64() / 1000;
        }
        if (time_us_64() / 1000 - lastChange4 > DEBOUNCE && reading4 != buttonState4) {
            buttonState4 = reading4;
            if (buttonState4 == 0) {
                lastConfirmedPress2 = time_us_64() / 1000;
            }
            if (buttonState4 == 1) {
                lastConfirmedRelease2 = time_us_64() / 1000;
                if (lastConfirmedRelease2 - lastConfirmedPress2 > morsePause) {
                    morseValue = 0;
                    exprValue = 0;
                    for (int i = 0; i < 10; i++) {
                        expr[i].value = 0.0;
                        expr[i].type = NUMBER;
                    }
                    displayChange = true;
                }
                else {
                    morseValue = 0;
                    displayChange = true;
                }
            }
        } 
        lastReading4 = reading4;

        //Morse to Numbers

        if (morseValue == 5) {
            
            // Validity Check
            int morseChange = 0;
            for (int i = 1; i < morseValue; i++) {
                if (morse[i] != morse[i - 1]) {
                    morseChange += 1;
                }
            }
            if (morseChange < 2) {
            checkMorse = true;
            }
            if (morseChange >= 2) {
                checkMorse = false;
                morseValue = 0;
                displayChange = true;
            }

            // 1-5
            if (morse[0] == 0 && checkMorse == true) {
                expr[exprValue].value = 0.0;
                expr[exprValue].type = NUMBER;
                for (int i = 0; i < morseValue; i++) {
                    if (morse[i] == 0 && checkMorse == true) {
                        expr[exprValue].value += 1.0;
                    }
                    else if (morse[i] == 1 && checkMorse == true) {
                        exprValue += 1;
                        morseValue = 0;
                        displayChange = true;
                        checkMorse = false;
                    }
                }
                if (expr[exprValue].value == 5.0 && checkMorse == true) {
                    exprValue += 1;
                    morseValue = 0;
                    displayChange = true;
                    checkMorse = false;
                }
            }

            // 6-10
            if (morse[0] == 1 && checkMorse == true) {
                expr[exprValue].value = 5.0;
                expr[exprValue].type = NUMBER;
                for (int i = 0; i < morseValue; i++) {
                    if (morse[i] == 1 && checkMorse == true) {
                        expr[exprValue].value += 1.0;
                    }
                    else if (morse[i] == 0 && checkMorse == true) {
                        exprValue += 1;
                        morseValue = 0;
                        displayChange = true;
                        checkMorse = false;
                    }
                }
                if (expr[exprValue].value == 10.0 && checkMorse == true) {
                    expr[exprValue].value = 0.0;
                    exprValue += 1;
                    morseValue = 0;
                    displayChange = true;
                    checkMorse = false;
                }
            }
        }

        //Execution

        if (execute == true) {

            sacrificeExprValue = exprValue;
            for (int i = 0; i < sacrificeExprValue; i++) {
                sacrificeExpr[i].type = expr[i].type;
                sacrificeExpr[i].value = expr[i].value;
            }

            // Combining Split Numbers

            for (int i = 0; i < sacrificeExprValue - 1; i++) {
                if (sacrificeExpr[i].type == NUMBER && sacrificeExpr[i + 1].type == NUMBER) {
                    sacrificeExpr[i].value = sacrificeExpr[i].value * 10 + sacrificeExpr[i + 1].value;
                    for (int x = i + 2; x < sacrificeExprValue; x++) {
                        sacrificeExpr[x - 1].type = sacrificeExpr[x].type;
                        sacrificeExpr[x - 1].value = sacrificeExpr[x].value;
                    }
                    sacrificeExprValue -= 1;
                    i -= 1;
                }
            }

            // Computing Numbers and Operations

            parenthesisThickness = 0;
            int endParenthesisValue = 0;

            for (int i = 0; i < sacrificeExprValue; i++) {
                if (sacrificeExpr[i].type == DECIMAL) {
                    int x = 0;
                    int rooksac = sacrificeExpr[i + 1].value;
                    while (rooksac != 0) {
                        rooksac = rooksac / 10;
                        x += 1;
                    }
                    sacrificeExpr[i - 1].value = sacrificeExpr[i - 1].value + sacrificeExpr[i + 1].value / pow(10, x);
                    for (int x = i; x < sacrificeExprValue - 2; x++) {
                        sacrificeExpr[x].type = sacrificeExpr[x + 2].type;
                        sacrificeExpr[x].value = sacrificeExpr[x + 2].value;
                    }
                    sacrificeExprValue -= 2;
                    i -= 1;
                }
                if (sacrificeExpr[i].type == PARENTHESIS) {
                    if (sacrificeExpr[i].value == 0) {

                        int skip = 0;
                        
                        for (int x = i + 1; !(sacrificeExpr[x].type == PARENTHESIS && sacrificeExpr[x].value == 1 && skip == 0); x++) {
                            if (sacrificeExpr[x].type == PARENTHESIS && sacrificeExpr[x].value == 0) {
                                skip += 1;
                            }
                            if (sacrificeExpr[x].type == PARENTHESIS && sacrificeExpr[x].value == 1 && skip > 0) {
                                skip -= 1;
                            }
                            if (sacrificeExpr[x].type != NUMBER && sacrificeExpr[x].type != PARENTHESIS) {
                                sacrificeExpr[x].value += 1;
                            }
                            if (sacrificeExpr[x + 1].type == PARENTHESIS && sacrificeExpr[x + 1].value == 1 && skip == 0) {
                                endParenthesisValue = x;
                            }
                        }

                        parenthesisThickness += 1;

                    }

                    for (int x = i; x < sacrificeExprValue - 1; x++) {
                        sacrificeExpr[x].type = sacrificeExpr[x + 1].type;
                        sacrificeExpr[x].value = sacrificeExpr[x + 1].value;
                    }
                    sacrificeExprValue -= 1;
                    i -= 1;

                    for (int x = endParenthesisValue; x < sacrificeExprValue - 1; x++) {
                        sacrificeExpr[x].type = sacrificeExpr[x + 1].type;
                        sacrificeExpr[x].value = sacrificeExpr[x + 1].value;
                    }
                    sacrificeExprValue -= 1;

                }
            }

            for (int i = 0; i < sacrificeExprValue; i++) {
                if (sacrificeExpr[i].type == X) {
                    graph = true;
                }
            }

            if (graph == false) {
                while (parenthesisThickness >= 0) {

                    for (int i = 0; i < sacrificeExprValue; i++) {
                        if (sacrificeExpr[i].type == Pi && sacrificeExpr[i].value == parenthesisThickness) {
                            if (sacrificeExpr[i - 1].type == NUMBER) {
                                sacrificeExprValue += 1;
                                for (int x = sacrificeExprValue - 1; x > i; x -= 1) {
                                    sacrificeExpr[x].type = sacrificeExpr[x - 1].type;
                                    sacrificeExpr[x].value = sacrificeExpr[x - 1].value;
                                }
                                sacrificeExpr[i].type = MULTIPLY;
                                sacrificeExpr[i].value = sacrificeExpr[i + 1].value;
                                sacrificeExpr[i + 1].type = NUMBER;
                                sacrificeExpr[i + 1].value = PI;
                                i -= 1;
                            }
                            else {
                                sacrificeExpr[i].type = NUMBER;
                                sacrificeExpr[i].value = PI;
                            }
                        }
                        if (sacrificeExpr[i].type == ANS && sacrificeExpr[i].value == parenthesisThickness) {
                            if (sacrificeExpr[i - 1].type == NUMBER) {
                                sacrificeExprValue += 1;
                                for (int x = sacrificeExprValue - 1; x > i; x -= 1) {
                                    sacrificeExpr[x].type = sacrificeExpr[x - 1].type;
                                    sacrificeExpr[x].value = sacrificeExpr[x - 1].value;
                                }
                                sacrificeExpr[i].type = MULTIPLY;
                                sacrificeExpr[i].value = sacrificeExpr[i + 1].value;
                                sacrificeExpr[i + 1].type = NUMBER;
                                sacrificeExpr[i + 1].value = answer;
                                i -= 1;
                            }
                            else {
                                sacrificeExpr[i].type = NUMBER;
                                sacrificeExpr[i].value = answer;
                            }
                        }
                    }

                    for (int i = 0; i < sacrificeExprValue; i++) {
                        if (sacrificeExpr[i].type == POWER && sacrificeExpr[i].value == parenthesisThickness) {
                            sacrificeExpr[i - 1].value = pow(sacrificeExpr[i - 1].value, sacrificeExpr[i + 1].value);
                            for (int x = i; x < sacrificeExprValue - 2; x++) {
                                sacrificeExpr[x].type = sacrificeExpr[x + 2].type;
                                sacrificeExpr[x].value = sacrificeExpr[x + 2].value;
                            }
                            sacrificeExprValue -= 2;
                            i -= 1;
                        }
                        if (sacrificeExpr[i].type == ROOT && sacrificeExpr[i].value == parenthesisThickness) {
                            sacrificeExpr[i - 1].value = pow(sacrificeExpr[i - 1].value, 1.0 / sacrificeExpr[i + 1].value);
                            for (int x = i; x < sacrificeExprValue - 2; x++) {
                                sacrificeExpr[x].type = sacrificeExpr[x + 2].type;
                                sacrificeExpr[x].value = sacrificeExpr[x + 2].value;
                            }
                            sacrificeExprValue -= 2;
                            i -= 1;
                        }
                        if (sacrificeExpr[i].type == FACTORIAL && sacrificeExpr[i].value == parenthesisThickness) {
                            int z = 1;
                            for (int x = 0; x < sacrificeExpr[i - 1].value; x++) {
                                z = (sacrificeExpr[i - 1].value - x) * z;
                            }
                            sacrificeExpr[i - 1].value = z;
                            for (int x = i; x < sacrificeExprValue - 1; x++) {
                                sacrificeExpr[x].type = sacrificeExpr[x + 1].type;
                                sacrificeExpr[x].value = sacrificeExpr[x + 1].value;
                            }
                            sacrificeExprValue -= 1;
                            i -= 1;
                        }
                    }

                    for (int i = 0; i < sacrificeExprValue; i++) {
                        if (sacrificeExpr[i].type == LOG && sacrificeExpr[i].value == parenthesisThickness) {
                            sacrificeExpr[i + 1].value = log10(sacrificeExpr[i + 1].value);
                            for (int x = i; x < sacrificeExprValue - 1; x++) {
                                sacrificeExpr[x].type = sacrificeExpr[x + 1].type;
                                sacrificeExpr[x].value = sacrificeExpr[x + 1].value;
                            }
                            sacrificeExprValue -= 1;
                            i -= 1;
                        }
                        if (sacrificeExpr[i].type == SIN && sacrificeExpr[i].value == parenthesisThickness) {
                            sacrificeExpr[i + 1].value = sin(sacrificeExpr[i + 1].value * PI / 180.0);
                            for (int x = i; x < sacrificeExprValue - 1; x++) {
                                sacrificeExpr[x].type = sacrificeExpr[x + 1].type;
                                sacrificeExpr[x].value = sacrificeExpr[x + 1].value;
                            }
                            sacrificeExprValue -= 1;
                            i -= 1;
                        }
                        if (sacrificeExpr[i].type == COS && sacrificeExpr[i].value == parenthesisThickness) {
                            sacrificeExpr[i + 1].value = cos(sacrificeExpr[i + 1].value * PI / 180.0);
                            for (int x = i; x < sacrificeExprValue - 1; x++) {
                                sacrificeExpr[x].type = sacrificeExpr[x + 1].type;
                                sacrificeExpr[x].value = sacrificeExpr[x + 1].value;
                            }
                            sacrificeExprValue -= 1;
                            i -= 1;
                        }
                        if (sacrificeExpr[i].type == TAN && sacrificeExpr[i].value == parenthesisThickness) {
                            sacrificeExpr[i + 1].value = tan(sacrificeExpr[i + 1].value * PI / 180.0);
                            for (int x = i; x < sacrificeExprValue - 1; x++) {
                                sacrificeExpr[x].type = sacrificeExpr[x + 1].type;
                                sacrificeExpr[x].value = sacrificeExpr[x + 1].value;
                            }
                            sacrificeExprValue -= 1;
                            i -= 1;
                        }
                    }
                
                    for (int i = 0; i < sacrificeExprValue; i++) {
                        if (sacrificeExpr[i].type == MULTIPLY && sacrificeExpr[i].value == parenthesisThickness) {
                            sacrificeExpr[i - 1].value = sacrificeExpr[i - 1].value * sacrificeExpr[i + 1].value;
                            for (int x = i; x < sacrificeExprValue - 2; x++) {
                                sacrificeExpr[x].type = sacrificeExpr[x + 2].type;
                                sacrificeExpr[x].value = sacrificeExpr[x + 2].value;
                            }
                            sacrificeExprValue -= 2;
                            i -= 1;
                        }
                        if (sacrificeExpr[i].type == DIVIDE && sacrificeExpr[i].value == parenthesisThickness) {
                            sacrificeExpr[i - 1].value = sacrificeExpr[i - 1].value / sacrificeExpr[i + 1].value;
                            for (int x = i; x < sacrificeExprValue - 2; x++) {
                                sacrificeExpr[x].type = sacrificeExpr[x + 2].type;
                                sacrificeExpr[x].value = sacrificeExpr[x + 2].value;
                            }
                            sacrificeExprValue -= 2;
                            i -= 1;
                        }
                    }

                    for (int i = 0; i < sacrificeExprValue; i++) {
                        if (sacrificeExpr[i].type == ADD && sacrificeExpr[i].value == parenthesisThickness) {
                            sacrificeExpr[i - 1].value = sacrificeExpr[i - 1].value + sacrificeExpr[i + 1].value;
                            for (int x = i; x < sacrificeExprValue - 2; x++) {
                                sacrificeExpr[x].type = sacrificeExpr[x + 2].type;
                                sacrificeExpr[x].value = sacrificeExpr[x + 2].value;
                            }
                            sacrificeExprValue -= 2;
                            i -= 1;
                        }
                        if (sacrificeExpr[i].type == SUBTRACT && sacrificeExpr[i].value == parenthesisThickness) {
                            sacrificeExpr[i - 1].value = sacrificeExpr[i - 1].value - sacrificeExpr[i + 1].value;
                            for (int x = i; x < sacrificeExprValue - 2; x++) {
                                sacrificeExpr[x].type = sacrificeExpr[x + 2].type;
                                sacrificeExpr[x].value = sacrificeExpr[x + 2].value;
                            }
                            sacrificeExprValue -= 2;
                            i -= 1;
                        }
                    }

                    parenthesisThickness -= 1;

                }

                answer = sacrificeExpr[0].value;
                showAnswer = true;

            }

        }

        execute = false;

        //Display

        if (displayChange == true) {

            ssd1306_clear();

            // Graph

            if (graph == true) {

                int lastX = 0;
                int lastY = 0;

                ssd1306_line(64, 0, 64, 64);
                ssd1306_line(0, 32, 128, 32);

                for (int XVALUE = -64; XVALUE < 64; XVALUE++) {

                    graphExprValue = sacrificeExprValue;
                    for (int i = 0; i < sacrificeExprValue; i ++) {
                        graphExpr[i].value = sacrificeExpr[i].value;
                        graphExpr[i].type = sacrificeExpr[i].type;
                    }

                    int sacrificeParenthesisThickness = parenthesisThickness;
                   
                    while (sacrificeParenthesisThickness >= 0) {

                    for (int i = 0; i < graphExprValue; i++) {
                        if (graphExpr[i].type == Pi && graphExpr[i].value == sacrificeParenthesisThickness) {
                            if (graphExpr[i - 1].type == NUMBER) {
                                graphExprValue += 1;
                                for (int x = graphExprValue - 1; x > i; x -= 1) {
                                    graphExpr[x].type = graphExpr[x - 1].type;
                                    graphExpr[x].value = graphExpr[x - 1].value;
                                }
                                graphExpr[i].type = MULTIPLY;
                                graphExpr[i].value = graphExpr[i + 1].value;
                                graphExpr[i + 1].type = NUMBER;
                                graphExpr[i + 1].value = PI;
                                i -= 1;
                            }
                            else {
                                graphExpr[i].type = NUMBER;
                                graphExpr[i].value = PI;
                            }
                        }
                        if (graphExpr[i].type == ANS && graphExpr[i].value == sacrificeParenthesisThickness) {
                            if (graphExpr[i - 1].type == NUMBER) {
                                graphExprValue += 1;
                                for (int x = graphExprValue - 1; x > i; x -= 1) {
                                    graphExpr[x].type = graphExpr[x - 1].type;
                                    graphExpr[x].value = graphExpr[x - 1].value;
                                }
                                graphExpr[i].type = MULTIPLY;
                                graphExpr[i].value = graphExpr[i + 1].value;
                                graphExpr[i + 1].type = NUMBER;
                                graphExpr[i + 1].value = answer;
                                i -= 1;
                            }
                            else {
                                graphExpr[i].type = NUMBER;
                                graphExpr[i].value = answer;
                            }
                        }

                        if (graphExpr[i].type == X && graphExpr[i].value == sacrificeParenthesisThickness) {
                            if (graphExpr[i - 1].type == NUMBER) {
                                graphExprValue += 1; 
                                for (int x = graphExprValue - 1; x > i; x -= 1) {
                                    graphExpr[x].type = graphExpr[x - 1].type;
                                    graphExpr[x].value = graphExpr[x - 1].value;
                                }
                                graphExpr[i].type = MULTIPLY;
                                graphExpr[i].value = graphExpr[i + 1].value;
                                graphExpr[i + 1].type = NUMBER;
                                graphExpr[i + 1].value = XVALUE;
                                i -= 1;
                            }
                            else {
                                graphExpr[i].type = NUMBER;
                                graphExpr[i].value = XVALUE;
                            }
                        }
                    }

                    for (int i = 0; i < graphExprValue; i++) {
                        if (graphExpr[i].type == POWER && graphExpr[i].value == sacrificeParenthesisThickness) {
                            graphExpr[i - 1].value = pow(graphExpr[i - 1].value, graphExpr[i + 1].value);
                            for (int x = i; x < graphExprValue - 2; x++) {
                                graphExpr[x].type = graphExpr[x + 2].type;
                                graphExpr[x].value = graphExpr[x + 2].value;
                            }
                            graphExprValue -= 2;
                            i -= 1;
                        }
                        if (graphExpr[i].type == ROOT && graphExpr[i].value == sacrificeParenthesisThickness) {
                            graphExpr[i - 1].value = pow(graphExpr[i - 1].value, 1.0 / graphExpr[i + 1].value);
                            for (int x = i; x < graphExprValue - 2; x++) {
                                graphExpr[x].type = graphExpr[x + 2].type;
                                graphExpr[x].value = graphExpr[x + 2].value;
                            }
                            graphExprValue -= 2;
                            i -= 1;
                        }
                        if (graphExpr[i].type == FACTORIAL && graphExpr[i].value == sacrificeParenthesisThickness) {
                            int z = 1;
                            for (int x = 0; x < graphExpr[i - 1].value; x++) {
                                z = (graphExpr[i - 1].value - x) * z;
                            }
                            graphExpr[i - 1].value = z;
                            for (int x = i; x < graphExprValue - 1; x++) {
                                graphExpr[x].type = graphExpr[x + 1].type;
                                graphExpr[x].value = graphExpr[x + 1].value;
                            }
                            graphExprValue -= 1;
                            i -= 1;
                        }
                    }

                    for (int i = 0; i < graphExprValue; i++) {
                        if (graphExpr[i].type == LOG && graphExpr[i].value == sacrificeParenthesisThickness) {
                            graphExpr[i + 1].value = log10(graphExpr[i + 1].value);
                            for (int x = i; x < sacrificeExprValue - 1; x++) {
                                graphExpr[x].type = graphExpr[x + 1].type;
                                graphExpr[x].value = graphExpr[x + 1].value;
                            }
                            graphExprValue -= 1;
                            i -= 1;
                        }
                        if (graphExpr[i].type == SIN && graphExpr[i].value == sacrificeParenthesisThickness) {
                            graphExpr[i + 1].value = sin(graphExpr[i + 1].value * PI / 180.0);
                            for (int x = i; x < graphExprValue - 1; x++) {
                                graphExpr[x].type = graphExpr[x + 1].type;
                                graphExpr[x].value = graphExpr[x + 1].value;
                            }
                            graphExprValue -= 1;
                            i -= 1;
                        }
                        if (graphExpr[i].type == COS && graphExpr[i].value == sacrificeParenthesisThickness) {
                            graphExpr[i + 1].value = cos(graphExpr[i + 1].value * PI / 180.0);
                            for (int x = i; x < graphExprValue - 1; x++) {
                                graphExpr[x].type = graphExpr[x + 1].type;
                                graphExpr[x].value = graphExpr[x + 1].value;
                            }
                            graphExprValue -= 1;
                            i -= 1;
                        }
                        if (graphExpr[i].type == TAN && graphExpr[i].value == sacrificeParenthesisThickness) {
                            graphExpr[i + 1].value = tan(graphExpr[i + 1].value * PI / 180.0);
                            for (int x = i; x < graphExprValue - 1; x++) {
                                graphExpr[x].type = graphExpr[x + 1].type;
                                graphExpr[x].value = graphExpr[x + 1].value;
                            }
                            graphExprValue -= 1;
                            i -= 1;
                        }
                    }
                
                    for (int i = 0; i < graphExprValue; i++) {
                        if (graphExpr[i].type == MULTIPLY && graphExpr[i].value == sacrificeParenthesisThickness) {
                            graphExpr[i - 1].value = graphExpr[i - 1].value * graphExpr[i + 1].value;
                            for (int x = i; x < graphExprValue - 2; x++) {
                                graphExpr[x].type = graphExpr[x + 2].type;
                                graphExpr[x].value = graphExpr[x + 2].value;
                            }
                            graphExprValue -= 2;
                            i -= 1;
                        }
                        if (graphExpr[i].type == DIVIDE && graphExpr[i].value == sacrificeParenthesisThickness) {
                            graphExpr[i - 1].value = graphExpr[i - 1].value / graphExpr[i + 1].value;
                            for (int x = i; x < graphExprValue - 2; x++) {
                                graphExpr[x].type = graphExpr[x + 2].type;
                                graphExpr[x].value = graphExpr[x + 2].value;
                            }
                            graphExprValue -= 2;
                            i -= 1;
                        }
                    }

                    for (int i = 0; i < graphExprValue; i++) {
                        if (graphExpr[i].type == ADD && graphExpr[i].value == sacrificeParenthesisThickness) {
                            graphExpr[i - 1].value = graphExpr[i - 1].value + graphExpr[i + 1].value;
                            for (int x = i; x < graphExprValue - 2; x++) {
                                graphExpr[x].type = graphExpr[x + 2].type;
                                graphExpr[x].value = graphExpr[x + 2].value;
                            }
                            graphExprValue -= 2;
                            i -= 1;
                        }
                        if (graphExpr[i].type == SUBTRACT && graphExpr[i].value == sacrificeParenthesisThickness) {
                            graphExpr[i - 1].value = graphExpr[i - 1].value - graphExpr[i + 1].value;
                            for (int x = i; x < graphExprValue - 2; x++) {
                                graphExpr[x].type = graphExpr[x + 2].type;
                                graphExpr[x].value = graphExpr[x + 2].value;
                            }
                            graphExprValue -= 2;
                            i -= 1;
                        }
                    }

                    sacrificeParenthesisThickness -= 1;

                }

                if (XVALUE > -64) {
                    ssd1306_line(lastX, lastY, XVALUE + 64, 32 - (int)graphExpr[0].value);
                }
                else {
                    ssd1306_line(XVALUE + 64, 32 - (int)graphExpr[0].value, XVALUE + 64, 32 - (int)graphExpr[0].value);
                }
                lastX = XVALUE + 64;
                lastY = 32 - (int)graphExpr[0].value;

                }

            }

            // Input Number/Operation Display

            if (graph == false) {

                int x[5] = {0, 0, 0, 0, 0};
                int xValue = 0;

                for (int i = 0; i < exprValue; i++) {

                    if (x[xValue] > 120) {
                        xValue += 1;
                    }

                    if (expr[i].type == NUMBER) {
                        snprintf(text, sizeof(text), "%d", (int)expr[i].value);
                        ssd1306_text(x[xValue], xValue * 8 + 16, text);
                        x[xValue] += 6;
                    }
                    if (expr[i].type == ADD) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "+");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == SUBTRACT) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "-");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == DIVIDE) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "/");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == MULTIPLY) {
                        ssd1306_line(x[xValue] + 3, xValue * 8 + 18, x[xValue] + 4, xValue * 8 + 18);
                        ssd1306_line(x[xValue] + 4, xValue * 8 + 18, x[xValue] + 4, xValue * 8 + 19);
                        ssd1306_line(x[xValue] + 4, xValue * 8 + 19, x[xValue] + 3, xValue * 8 + 19);
                        x[xValue] += 6;
                    }
                    if (expr[i].type == POWER) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "E");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == ROOT) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "R");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == DECIMAL) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, ".");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == LOG) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "L");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == SIN) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "S");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == COS) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "C");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == TAN) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "T");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == FACTORIAL) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "F");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == X) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "X");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == Pi) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "P");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == ANS) {
                        ssd1306_text(x[xValue], xValue * 8 + 16, "A");
                        x[xValue] += 6;
                    }
                    if (expr[i].type == PARENTHESIS) {
                        if (expr[i].value == 1) {
                            ssd1306_text(x[xValue], xValue * 8 + 16, ")");
                        }
                        else {
                            ssd1306_text(x[xValue], xValue * 8 + 16, "(");
                        }
                        x[xValue] += 6;
                    }
                }

                // Answer Display

                if (showAnswer == true) {
                    snprintf(text, sizeof(text), "%.2f", answer);
                    ssd1306_text(0, 0, text);
                }

                //Morse Display

                for (int i = 0; i < morseValue; i++) {
                    if (morse[i] == 1) {
                        ssd1306_line(i * 10 + 2, 60, i * 10 + 8, 60);
                        ssd1306_line(i * 10 + 2, 61, i * 10 + 8, 61);
                    }
                    if (morse[i] == 0) {
                        ssd1306_line(i * 10 + 4, 60, i * 10 + 5, 60);
                        ssd1306_line(i * 10 + 4, 61, i * 10 + 5, 61);
                    }
                }

            }
            
            ssd1306_show(i2c0, OLED_ADDR);
        }

        displayChange = false;
        execute = false;
        graph = false;

    }
}
