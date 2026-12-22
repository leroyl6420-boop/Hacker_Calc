#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "ssd1306.h"
#include <cstdio>
#include <cmath>

int main() {
    
    //Components

    // Buttons
    const uint BUTTONBL = 0;
    const uint BUTTONBR = 1;
    const uint BUTTONTL = 3;
    const uint BUTTONTR = 4;

    // Switches
    const uint SWBLB = 5;
    const uint SWBLA = 6;
    const uint SWTLB = 7;
    const uint SWTLA = 10;
    const uint SWTRA = 12;
    const uint SWTRB = 13;
    const uint SWBRA = 14;
    const uint SWBRB = 15;

    // OLED
    const uint SDA = 8;
    const uint SCL = 9;
    const uint8_t OLED_ADDR = 0x3C;

    //############################################################

    // Debounce

    const uint DEBOUNCE = 30;

    // Individual Buttons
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
    uint64_t lastConfirmedPress3 = 0;
    uint64_t lastConfirmedRelease3 = 0;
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

    // Variables

    // Set #'s
    const double PI = 3.14159265;
    double radians = 0.0;

    // Checks
    bool displayChange = true;
    bool checkMorse = false;
    
    // Variable Printing
    char text[20];
    
    // Switches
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

    //############################################################

    // Initialization

    // Buttons
    gpio_init(BUTTONBR);
    gpio_init(BUTTONBL);
    gpio_init(BUTTONTL);
    gpio_init(BUTTONTR);

    //Switches
    gpio_init(SWBLB);
    gpio_init(SWBLA);
    gpio_init(SWTLB);
    gpio_init(SWTLA);
    gpio_init(SWTRA);
    gpio_init(SWTRB);
    gpio_init(SWBRA);
    gpio_init(SWBRB);
    
    //OLED
    i2c_init(i2c0, 100000);
    
    // Hardware Functions

    // OLED
    gpio_set_function(SDA, GPIO_FUNC_I2C);
    gpio_set_function(SCL, GPIO_FUNC_I2C);

    gpio_pull_up(SCL);
    gpio_pull_up(SDA);

    ssd1306_init(i2c0, OLED_ADDR);

    // Buttons
    gpio_set_dir(BUTTONBL, GPIO_IN);
    gpio_set_dir(BUTTONBR, GPIO_IN);
    gpio_set_dir(BUTTONTL, GPIO_IN);
    gpio_set_dir(BUTTONTR, GPIO_IN);

    gpio_pull_up(BUTTONTL);
    gpio_pull_up(BUTTONTR);
    gpio_pull_up(BUTTONBL);
    gpio_pull_up(BUTTONBR);

    // Switches
    gpio_set_dir(SWBLA, GPIO_IN);
    gpio_set_dir(SWBLB, GPIO_IN);
    gpio_set_dir(SWTLA, GPIO_IN);
    gpio_set_dir(SWTLB, GPIO_IN);
    gpio_set_dir(SWTRA, GPIO_IN);
    gpio_set_dir(SWTRB, GPIO_IN);
    gpio_set_dir(SWBRA, GPIO_IN);
    gpio_set_dir(SWBRB, GPIO_IN);

    gpio_pull_up(SWTLA);
    gpio_pull_up(SWTLB);
    gpio_pull_up(SWTRA);
    gpio_pull_up(SWTRB);
    gpio_pull_up(SWBLA);
    gpio_pull_up(SWBLB);
    gpio_pull_up(SWBRA);
    gpio_pull_up(SWBRB);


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
