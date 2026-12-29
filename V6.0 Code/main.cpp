#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "ssd1306.h"
#include <cstdio>
#include <cmath>

int main() {
    
    //Components

    // Buttons
    const uint rows[3] = {15, 26, 27};
    const uint cols[5] = {14, 13, 12, 11, 10};

    // Switches
    const uint SWTLB = 0;
    const uint SWTRA = 2;
    const uint SWBLB = 1;
    const uint SWBRA = 3;

    // OLED
    const uint SDA = 8;
    const uint SCL = 9;
    const uint8_t OLED_ADDR = 0x3C;

    //############################################################

    // Debounce

    const uint DEBOUNCE = 30;

    bool lastReading[3][5] = {};
    bool buttonState[3][5] = {};
    uint64_t lastChange[3][5] = {};

    bool justPressed[3][5] = {};

    uint64_t lastCPC = 0;
    uint64_t lastCRC = 0;

    int clearingReleaseTime = 250;

    bool clearPressed = false;

    //############################################################

    // Morse

    uint64_t lastConfirmedPress1 = 0;
    uint64_t lastConfirmedRelease1 = 0;
    uint64_t lastConfirmedPress2 = 0;
    uint64_t lastConfirmedRelease2 = 0;
    int morse[5]; 
    int morsePause = 250;
    int morseValue = 0;

    // Parenthesis Check
    uint64_t lastConfirmedPressParenthesis = 0;
    uint64_t lastConfirmedReleaseParenthesis = 0;
    bool endParenthesis = false;

    //############################################################

    // Arrays

    enum TokenType {NUMBER, ADD, SUBTRACT, MULTIPLY, DIVIDE, POWER, ROOT, DECIMAL, PARENTHESIS, SIN, COS, TAN, LOG, Pi, X, FACTORIAL, ANS};
    struct Token {TokenType type; double value;};

    // Input
    Token expr[99];
    int exprValue = 0;

    // Conversion

    Token conversionExpr[99];
    int conversionExprValue = 0;

    // Calculation
    Token calculationExpr[99];
    int calculationExprValue = 0;

    double answer = 0;
    bool showAnswer = false;

    int parenthesisThickness = 0;

    int calculationParenthesisThickness = 0;

    // Graph

    bool graph = false;

    int graphAnswers[130];
    int graphAnswersValue = 0;

    int lastX = 0;
    int lastY = 0;
    
    // ############################################################

    // Set #'s
    const double PI = 3.14159265;
    double radians = 0.0;

    // Checks
    bool displayChange = true;
    bool execute = false;
    
    // Variable Printing
    char text[20];
    
    // Switches
    int TL = 0;
    int TR = 0;
    int BL = 0;
    int BR = 0;
    int lastTL = 0;
    int lastTR = 0;
    int lastBL = 0;
    int lastBR = 0;
    bool TLChange = true;
    bool TRChange = false;
    bool BLChange = false;
    bool BRChange = false;

    //############################################################

    // Initialization

    // Buttons
    for (int r = 0; r < 3; r++) {
        gpio_init(rows[r]);
        gpio_set_dir(rows[r], GPIO_IN);
        gpio_disable_pulls(rows[r]);
        gpio_put(rows[r], 0);
    }

    for (int c = 0; c < 5; c++) {
        gpio_init(cols[c]);
        gpio_set_dir(cols[c], GPIO_IN);
        gpio_pull_up(cols[c]);
    }

    //Switches
    gpio_init(SWBLB);
    gpio_init(SWTLB);
    gpio_init(SWTRA);
    gpio_init(SWBRA);
    
    //OLED
    i2c_init(i2c0, 100000);
    
    // Hardware Functions

    // OLED
    gpio_set_function(SDA, GPIO_FUNC_I2C);
    gpio_set_function(SCL, GPIO_FUNC_I2C);

    gpio_pull_up(SCL);
    gpio_pull_up(SDA);

    ssd1306_init(i2c0, OLED_ADDR);

    // Switches
    gpio_set_dir(SWBLB, GPIO_IN);
    gpio_set_dir(SWTLB, GPIO_IN);
    gpio_set_dir(SWTRA, GPIO_IN);
    gpio_set_dir(SWBRA, GPIO_IN);

    gpio_pull_up(SWTLB);
    gpio_pull_up(SWTRA);
    gpio_pull_up(SWBLB);
    gpio_pull_up(SWBRA);


    TL = !gpio_get(SWTLB);
    TR = gpio_get(SWTRA);
    BL = !gpio_get(SWBLB);
    BR = gpio_get(SWBRA);
    lastTL = TL;
    lastTR = TR;
    lastBL = BL;
    lastBR = BR;

    while (true) {

        //Switch Inputs
        TL = !gpio_get(SWTLB);
        if (lastTL != TL) {
            TLChange = true;
            TRChange = false;
            BLChange = false;
            BRChange = false;
            if (TL == 0) {
                TL = 0;
            } else {
                TL = 1;
            }
        }
        lastTL = TL;

        TR = gpio_get(SWTRA);
        if (lastTR != TR) {
            TRChange = true;
            BRChange = false;
            BLChange = false;
            TLChange = false;
            if (TR == 0) {
                TR = 0;
            } else {
                TR = 1;
            }
        }
        lastTR = TR;

        BL = !gpio_get(SWBLB);
        if (lastBL != BL) {
            BLChange = true;
            BRChange = false;
            TLChange = false;
            TRChange = false;
            if (BL == 0) {
                BL = 0;
            } else {
                BL = 1;
            }
        }
        lastBL = BL;

        BR = gpio_get(SWBRA);
        if (lastBR != BR) {
            BRChange = true;
            BLChange = false;
            TLChange = false;
            TRChange = false;
            if (BR == 0) {
                BR = 0;
            } else { 
                BR = 1;
            }
        }
        lastBR = BR;

        // Button Inputs
        
        for (int r = 0; r < 3; r++) {

            gpio_set_dir(rows[r], GPIO_OUT);
            gpio_put(rows[r], 0);

            sleep_us(100);


            for (int c = 0; c < 5; c++) {

                int now = time_us_64() / 1000;
                bool reading = gpio_get(cols[c]);

                if (lastReading[r][c] != reading) {
                    lastChange[r][c] = now;
                }

                if ((now - lastChange[r][c]) > DEBOUNCE && buttonState[r][c] == reading) {
                    if (reading == 0) {
                        buttonState[r][c] = true;
                        justPressed[r][c] = true;
                    } else {
                        buttonState[r][c] = false;
                    }
                }

                lastReading[r][c] = reading;

            }

            gpio_set_dir(rows[r], GPIO_IN);

        }



        if (buttonState[0][0] == true && justPressed [0][0] == true) {
            expr[exprValue].value = 1;
            expr[exprValue].type = NUMBER;
            exprValue += 1;
            displayChange = true;
        } else if (buttonState[0][1] == true && justPressed[0][1] == true) {
            expr[exprValue].value = 2;
            expr[exprValue].type = NUMBER;
            exprValue += 1;
            displayChange = true;
        } else if (buttonState[0][2] == true && justPressed[0][2] == true) {
            expr[exprValue].value = 3;
            expr[exprValue].type = NUMBER;
            exprValue += 1;
            displayChange = true;
        } else if (buttonState[1][0] == true && justPressed[1][0] == true) {
            expr[exprValue].value = 4;
            expr[exprValue].type = NUMBER;
            exprValue += 1;
            displayChange = true;
        } else if (buttonState[1][1] == true && justPressed[1][1] == true) {
            expr[exprValue].value = 5; 
            expr[exprValue].type = NUMBER;
            exprValue += 1;
            displayChange = true;
        } else if (buttonState[1][2] == true && justPressed[1][2] == true) {
            expr[exprValue].value = 6;
            expr[exprValue].type = NUMBER;
            exprValue += 1;
            displayChange = true;
        } else if (buttonState[2][0] == true && justPressed[2][0] == true) {
            expr[exprValue].value = 7;
            expr[exprValue].type = NUMBER;
            exprValue += 1;
            displayChange = true;
        } else if (buttonState[2][1] == true && justPressed[2][1] == true) {
            expr[exprValue].value = 8;
            expr[exprValue].type = NUMBER;
            exprValue += 1;
            displayChange = true;
        } else if (buttonState[2][2] == true && justPressed[2][2] == true) {
            expr[exprValue].value = 9;
            expr[exprValue].type = NUMBER;
            exprValue += 1;
            displayChange = true;
        } else if (buttonState[2][3] == true && justPressed[2][3] == true) {
            expr[exprValue].value = 0;
            expr[exprValue].type = NUMBER;
            exprValue += 1;
            displayChange = true;
        } else if (buttonState[0][3] == true && justPressed[0][3] == true) {
            expr[exprValue].value = 0;

            if (TLChange == true) {
                if (TL == 0) {
                    expr[exprValue].type = ADD;
                } else {
                    expr[exprValue].type = MULTIPLY;
                }
            } else if (TRChange == true) {
                if (TR == 0) {
                    expr[exprValue].type = POWER;
                } else {
                    expr[exprValue].type = ROOT;
                }
            } else if (BLChange == true) {
                if (BL == 0) {
                    expr[exprValue].type = SUBTRACT;
                } else {
                    expr[exprValue].type = DIVIDE;
                }
            } else if (BRChange == true) {
                if (BR == 0) {
                    expr[exprValue].type = DECIMAL;
                } else {
                    lastConfirmedPressParenthesis = time_us_64() / 1000;
                    endParenthesis = true;
                    exprValue -= 1;
                }
            }

            exprValue += 1;
            displayChange = true;
        } else if (buttonState[1][3] == true && justPressed[1][3] == true) {
            expr[exprValue].value = 0;

            if (TLChange == true) {
                if (TL == 0) {
                    expr[exprValue].type = X;
                } else {
                    expr[exprValue].type = ANS;
                }
            } else if (TRChange == true) {
                if (TR == 0) {
                    expr[exprValue].type = SIN;
                } else {
                    expr[exprValue].type = COS;
                }
            } else if (BLChange == true) {
                if (BL == 0) {
                    expr[exprValue].type = LOG;
                } else {
                    expr[exprValue].type = FACTORIAL;
                }
            } else if (BRChange == true) {
                if (BR == 0) {
                    expr[exprValue].type = TAN;
                } else {
                    expr[exprValue].type = Pi;
                }
            }

            exprValue += 1;
            displayChange = true;
        } else if (buttonState[2][4] == true && justPressed[2][4] == true) {
            lastCPC = time_us_64() / 1000;
            clearPressed = true;
            justPressed[2][4] = false;
        } else if (buttonState[0][4] == true && justPressed[0][4] == true) {
            execute = true;
            displayChange = true;
        }

        if (clearPressed == true) {
            if (buttonState[2][4] == false) {
                lastCRC = time_us_64() / 1000;
                if (lastCRC - lastCPC > clearingReleaseTime) {
                    exprValue = 0;
                } else {
                    if (exprValue > 0) {
                        exprValue -= 1;
                    }
                }
                clearPressed = false;
                displayChange = true;
            }
        }

        if (endParenthesis == true) {
            if (buttonState[0][3] == false) {
                lastConfirmedReleaseParenthesis = time_us_64() / 1000;
                if (lastConfirmedReleaseParenthesis - lastConfirmedPressParenthesis > clearingReleaseTime) {
                    expr[exprValue].type = PARENTHESIS;
                    expr[exprValue].value = 1.0;
                } else {
                    expr[exprValue].type = PARENTHESIS;
                }
                endParenthesis = false;
                exprValue += 1;
                displayChange = true;
            }
        }

        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 5; c++) {
                justPressed[r][c] = false;
            }
        }


        //Execution

        if (execute == true && exprValue > 0) {

            // Info Transfer for Conversion

            conversionExprValue = exprValue;
            for (int i = 0; i < conversionExprValue; i++) {
                conversionExpr[i].type = expr[i].type;
                conversionExpr[i].value = expr[i].value;
            }

            // Decimals

            for (int i = 0; i < conversionExprValue; i++) {
                if (conversionExpr[i].type == DECIMAL) {
                    int x = 1;
                    while (i + 2 < conversionExprValue && conversionExpr[i + 1].type == NUMBER && conversionExpr[i + 2].type == NUMBER) {
                        conversionExpr[i + 1].value = conversionExpr[i + 1].value + conversionExpr[i + 2].value / pow(10, x);
                        x += 1;
                        for (int y = i + 2; y < conversionExprValue - 1; y++) {
                            conversionExpr[y].type = conversionExpr[y + 1].type;
                            conversionExpr[y].value = conversionExpr[y + 1].value;
                        }
                        conversionExprValue -= 1;
                    }
                    conversionExpr[i - 1].value = conversionExpr[i - 1].value + conversionExpr[i + 1].value / 10;
                    for (int y = i; y < conversionExprValue - 2; y++) {
                        conversionExpr[y].value = conversionExpr[y + 2].value;
                        conversionExpr[y].type = conversionExpr[y + 2].type;
                    }
                    conversionExprValue -= 2;
                    i -= 1;
                }
            }

            // Combining Split Numbers

            for (int i = 0; i < conversionExprValue - 1; i++) {
                if (conversionExpr[i].type == NUMBER && conversionExpr[i + 1].type == NUMBER) {
                    conversionExpr[i].value = conversionExpr[i].value * 10 + conversionExpr[i + 1].value;
                    for (int x = i + 2; x < conversionExprValue; x++) {
                        conversionExpr[x - 1].type = conversionExpr[x].type;
                        conversionExpr[x - 1].value = conversionExpr[x].value;
                    }
                    conversionExprValue -= 1;
                    i -= 1;
                }
            }

            // Processing Parenthesis

            parenthesisThickness = 0;
            int endParenthesisValue = 0;

            for (int i = 0; i < conversionExprValue; i++) {
                if (conversionExpr[i].type == PARENTHESIS) {
                    if (conversionExpr[i].value == 0) {

                        int skip = 0;
                        
                        for (int x = i + 1; !(conversionExpr[x].type == PARENTHESIS && conversionExpr[x].value == 1 && skip == 0); x++) {
                            if (conversionExpr[x].type == PARENTHESIS && conversionExpr[x].value == 0) {
                                skip += 1;
                            }
                            if (conversionExpr[x].type == PARENTHESIS && conversionExpr[x].value == 1 && skip > 0) {
                                skip -= 1;
                            }
                            if (conversionExpr[x].type != NUMBER && conversionExpr[x].type != PARENTHESIS) {
                                conversionExpr[x].value += 1;
                            }
                            if (conversionExpr[x + 1].type == PARENTHESIS && conversionExpr[x + 1].value == 1 && skip == 0) {
                                endParenthesisValue = x;
                            }
                        }

                        parenthesisThickness += 1;

                    }

                    for (int x = i; x < conversionExprValue - 1; x++) {
                        conversionExpr[x].type = conversionExpr[x + 1].type;
                        conversionExpr[x].value = conversionExpr[x + 1].value;
                    }
                    conversionExprValue -= 1;
                    i -= 1;

                    for (int x = endParenthesisValue; x < conversionExprValue - 1; x++) {
                        conversionExpr[x].type = conversionExpr[x + 1].type;
                        conversionExpr[x].value = conversionExpr[x + 1].value;
                    }
                    conversionExprValue -= 1;

                }
            }

            // Detecting Graph

            graphAnswersValue = 1;

            for (int i = 0; i < conversionExprValue; i++) {
                if (conversionExpr[i].type == X) {
                    graph = true;
                    graphAnswersValue = 128;
                    for (int i = 0; i < graphAnswersValue; i++) {
                        graphAnswers[i] = 0;
                    }
                }
            }

            // Computing

            while (graphAnswersValue > 0) {

                // Info Transfer for Computing

                calculationParenthesisThickness = parenthesisThickness;

                calculationExprValue = conversionExprValue;
                for (int i = 0; i < calculationExprValue; i++) {
                calculationExpr[i].type = conversionExpr[i].type;
                calculationExpr[i].value = conversionExpr[i].value;
                }

                while (calculationParenthesisThickness >= 0) {

                    for (int i = 0; i < calculationExprValue; i++) {
                        if (calculationExpr[i].type == Pi && calculationExpr[i].value == calculationParenthesisThickness) {
                            if (i > 0 && calculationExpr[i - 1].type == NUMBER) {
                                calculationExprValue += 1;
                                for (int x = calculationExprValue - 1; x > i; x -= 1) {
                                    calculationExpr[x].type = calculationExpr[x - 1].type;
                                    calculationExpr[x].value = calculationExpr[x - 1].value;
                                }
                                calculationExpr[i].type = MULTIPLY;
                                calculationExpr[i].value = calculationExpr[i + 1].value;
                                calculationExpr[i + 1].type = NUMBER;
                                calculationExpr[i + 1].value = PI;
                                i -= 1;
                            }
                            else {
                                calculationExpr[i].type = NUMBER;
                                calculationExpr[i].value = PI;
                            }
                        }
                        if (calculationExpr[i].type == ANS && calculationExpr[i].value == calculationParenthesisThickness) {
                            if (i > 0 && calculationExpr[i - 1].type == NUMBER) {
                                calculationExprValue += 1;
                                for (int x = calculationExprValue - 1; x > i; x -= 1) {
                                    calculationExpr[x].type = calculationExpr[x - 1].type;
                                    calculationExpr[x].value = calculationExpr[x - 1].value;
                                }
                                calculationExpr[i].type = MULTIPLY;
                                calculationExpr[i].value = calculationExpr[i + 1].value;
                                calculationExpr[i + 1].type = NUMBER;
                                calculationExpr[i + 1].value = answer;
                                i -= 1;
                            }
                            else {
                                calculationExpr[i].type = NUMBER;
                                calculationExpr[i].value = answer;
                            }
                        }
                        if (calculationExpr[i].type == X && calculationExpr[i].value == calculationParenthesisThickness) {
                            if (i > 0 && calculationExpr[i - 1].type == NUMBER) {
                                calculationExprValue += 1;
                                for (int x = calculationExprValue - 1; x > i; x -= 1) {
                                    calculationExpr[x].type = calculationExpr[x - 1].type;
                                    calculationExpr[x].value = calculationExpr[x - 1].value;
                                }
                                calculationExpr[i].type = MULTIPLY;
                                calculationExpr[i].value = calculationExpr[i + 1].value;
                                calculationExpr[i + 1].type = NUMBER;
                                calculationExpr[i + 1].value = graphAnswersValue - 64;
                            }
                            else {
                                calculationExpr[i].type = NUMBER;
                                calculationExpr[i].value = graphAnswersValue - 64;
                            }
                        }
                    }

                    for (int i = 0; i < calculationExprValue; i++) {
                        if (calculationExpr[i].type == POWER && calculationExpr[i].value == calculationParenthesisThickness) {
                            calculationExpr[i - 1].value = pow(calculationExpr[i - 1].value, calculationExpr[i + 1].value);
                            for (int x = i; x < calculationExprValue - 2; x++) {
                                calculationExpr[x].type = calculationExpr[x + 2].type;
                                calculationExpr[x].value = calculationExpr[x + 2].value;
                            }
                            calculationExprValue -= 2;
                            i -= 1;
                        }
                        if (calculationExpr[i].type == ROOT && calculationExpr[i].value == calculationParenthesisThickness) {
                            calculationExpr[i - 1].value = pow(calculationExpr[i - 1].value, 1.0 / calculationExpr[i + 1].value);
                            for (int x = i; x < calculationExprValue - 2; x++) {
                                calculationExpr[x].type = calculationExpr[x + 2].type;
                                calculationExpr[x].value = calculationExpr[x + 2].value;
                            }
                            calculationExprValue -= 2;
                            i -= 1;
                        }
                        if (calculationExpr[i].type == FACTORIAL && calculationExpr[i].value == calculationParenthesisThickness) {
                            int z = 1;
                            for (int x = 0; x < calculationExpr[i - 1].value; x++) {
                                z = (calculationExpr[i - 1].value - x) * z;
                            }
                            calculationExpr[i - 1].value = z;
                            for (int x = i; x < calculationExprValue - 1; x++) {
                                calculationExpr[x].type = calculationExpr[x + 1].type;
                                calculationExpr[x].value = calculationExpr[x + 1].value;
                            }
                            calculationExprValue -= 1;
                            i -= 1;
                        }
                    }

                    for (int i = 0; i < calculationExprValue; i++) {
                        if (calculationExpr[i].type == LOG && calculationExpr[i].value == calculationParenthesisThickness) {
                            calculationExpr[i + 1].value = log10(calculationExpr[i + 1].value);
                            for (int x = i; x < calculationExprValue - 1; x++) {
                                calculationExpr[x].type = calculationExpr[x + 1].type;
                                calculationExpr[x].value = calculationExpr[x + 1].value;
                            }
                            calculationExprValue -= 1;
                            i -= 1;
                        }
                        if (calculationExpr[i].type == SIN && calculationExpr[i].value == calculationParenthesisThickness) {
                            calculationExpr[i + 1].value = sin(calculationExpr[i + 1].value * PI / 180.0);
                            for (int x = i; x < calculationExprValue - 1; x++) {
                                calculationExpr[x].type = calculationExpr[x + 1].type;
                                calculationExpr[x].value = calculationExpr[x + 1].value;
                            }
                            calculationExprValue -= 1;
                            i -= 1;
                        }
                        if (calculationExpr[i].type == COS && calculationExpr[i].value == calculationParenthesisThickness) {
                            calculationExpr[i + 1].value = cos(calculationExpr[i + 1].value * PI / 180.0);
                            for (int x = i; x < calculationExprValue - 1; x++) {
                                calculationExpr[x].type = calculationExpr[x + 1].type;
                                calculationExpr[x].value = calculationExpr[x + 1].value;
                            }
                            calculationExprValue -= 1;
                            i -= 1;
                        }
                        if (calculationExpr[i].type == TAN && calculationExpr[i].value == calculationParenthesisThickness) {
                            calculationExpr[i + 1].value = tan(calculationExpr[i + 1].value * PI / 180.0);
                            for (int x = i; x < calculationExprValue - 1; x++) {
                                calculationExpr[x].type = calculationExpr[x + 1].type;
                                calculationExpr[x].value = calculationExpr[x + 1].value;
                            }
                            calculationExprValue -= 1;
                            i -= 1;
                        }
                    }
                
                    for (int i = 0; i < calculationExprValue; i++) {
                        if (calculationExpr[i].type == MULTIPLY && calculationExpr[i].value == calculationParenthesisThickness) {
                            calculationExpr[i - 1].value = calculationExpr[i - 1].value * calculationExpr[i + 1].value;
                            for (int x = i; x < calculationExprValue - 2; x++) {
                                calculationExpr[x].type = calculationExpr[x + 2].type;
                                calculationExpr[x].value = calculationExpr[x + 2].value;
                            }
                            calculationExprValue -= 2;
                            i -= 1;
                        }
                        if (calculationExpr[i].type == DIVIDE && calculationExpr[i].value == calculationParenthesisThickness) {
                            calculationExpr[i - 1].value = calculationExpr[i - 1].value / calculationExpr[i + 1].value;
                            for (int x = i; x < calculationExprValue - 2; x++) {
                                calculationExpr[x].type = calculationExpr[x + 2].type;
                                calculationExpr[x].value = calculationExpr[x + 2].value;
                            }
                            calculationExprValue -= 2;
                            i -= 1;
                        }
                    }

                    for (int i = 0; i < calculationExprValue; i++) {
                        if (calculationExpr[i].type == ADD && calculationExpr[i].value == calculationParenthesisThickness) {
                            calculationExpr[i - 1].value = calculationExpr[i - 1].value + calculationExpr[i + 1].value;
                            for (int x = i; x < calculationExprValue - 2; x++) {
                                calculationExpr[x].type = calculationExpr[x + 2].type;
                                calculationExpr[x].value = calculationExpr[x + 2].value;
                            }
                            calculationExprValue -= 2;
                            i -= 1;
                        }
                        if (calculationExpr[i].type == SUBTRACT && calculationExpr[i].value == calculationParenthesisThickness) {
                            calculationExpr[i - 1].value = calculationExpr[i - 1].value - calculationExpr[i + 1].value;
                            for (int x = i; x < calculationExprValue - 2; x++) {
                                calculationExpr[x].type = calculationExpr[x + 2].type;
                                calculationExpr[x].value = calculationExpr[x + 2].value;
                            }
                            calculationExprValue -= 2;
                            i -= 1;
                        }
                    }

                    calculationParenthesisThickness -= 1;

                }

                if (graph == true) {
                    if (std::isfinite(calculationExpr[0].value)) {
                        graphAnswers[graphAnswersValue] = (int)calculationExpr[0].value;
                    }
                }

                graphAnswersValue -= 1;

            }

            if (graph == false) {
                answer = calculationExpr[0].value;
                showAnswer = true;
            } 

        }

        execute = false;

        //Display


        if (displayChange == true) {

            ssd1306_clear();

            // Graph

            if (graph == true) {

                ssd1306_line(64, 0, 64, 64);
                ssd1306_line(0, 32, 128, 32);

                for (int i = 1; i <= 128; i++) {
                    if (i != 1) {
                        ssd1306_line(lastX, lastY, i, 32 - graphAnswers[i]);
                    }
                    lastX = i;
                    lastY = 32 - graphAnswers[i];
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

                // Morse Display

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
