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

    bool notes = false;

    bool start = true;

    bool help = false;

    bool formulas = false;

    int set = 0;

    int question = 0;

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

                if (help == true) {
                    if (question == 0) {
                        question = 20;
                    }
                    else {
                        question = 0;
                    }
                    displayChange = true;
                }

                if (formulas == true) {
                    set += 1;
                }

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
                if (help == false && question != 21) {
                    displayChange = true;
                }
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

                if (help == true && question == 0) {
                    question = 21;
                    displayChange = true;
                } 

                if (aChange == true) {
                    if (a == 0) {
                        if (bChange == true) {
                            if (b == 0) {
                                expr[exprValue].type = ADD;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                                question = 1;
                            }
                            else {
                                expr[exprValue].type = MULTIPLY;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                                question = 2;
                            }
                        }
                        if (dChange == true) {
                            if (d == 0) {
                                expr[exprValue].type = SUBTRACT;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                                question = 3;
                            }
                            else {
                                expr[exprValue].type = DIVIDE;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                                question = 4;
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
                                question = 5;
                            }
                            else {
                                expr[exprValue].type = ROOT;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                                question = 6;
                            }
                        }
                        if (dChange == true) {
                            if (d == 0) {
                                expr[exprValue].type = DECIMAL;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                                question = 7;
                            }
                            else {
                                lastConfirmedPress3 = time_us_64() / 1000;
                                endParenthesis = true;
                                question = 8;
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
                                question = 9;
                            }
                            else {
                                expr[exprValue].type = SIN;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                                question = 10;
                            }
                        }
                        if (dChange == true) {
                            if (d == 0) {
                                expr[exprValue].type = COS;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                                question = 11;
                            }
                            else {
                                expr[exprValue].type = TAN;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                                question = 12; 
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
                                question = 13;
                            }
                            else {
                                expr[exprValue].type = Pi;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                                question = 14;
                            }
                        }
                        if (dChange == true) {
                            if (d == 0) {
                                expr[exprValue].type = FACTORIAL;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                                question = 15;
                            }
                            else {
                                expr[exprValue].type = ANS;
                                expr[exprValue].value = 0.0;
                                exprValue += 1;
                                displayChange = true;
                                question = 16;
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

                if (help == true) {
                    if (question == 0) {
                        question = 22;
                    }
                    else {
                        question = 0;
                    }
                    displayChange = true;
                }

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
                if (help == true) {
                    help = false;
                }
                if (formulas == true) {
                    formulas = false;
                }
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

            // Notes Check

            if (morse[0] == 0 && morse [1] == 1 && morse[2] == 0 && morse[3] == 0 && morse[4] == 0) {
                notes = true;
            }

            // Help Check

            if (morse[0] == 0 && morse[1] == 0 && morse[2] == 1 && morse[3] == 0 && morse[4] == 0) {
                help = true;
                question = 0;
            }

            // Formula Check

            if (morse[0] == 0 && morse[1] == 0 && morse[2] == 0 && morse[3] == 1 && morse[4] == 0) {
                formulas = true;
                set = 0;
            }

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

            if (notes == true) {

                ssd1306_clear();

                ssd1306_text(50, 0, "LEFT");
                ssd1306_text(0, 10, "1");
                ssd1306_text(30, 10, "2");
                ssd1306_text(60, 10, "3");
                ssd1306_text(90, 10, "4");

                ssd1306_text(100, 20, "1");
                ssd1306_text(100, 30, "2");
                ssd1306_text(100, 40, "3");
                ssd1306_text(100, 50, "4");
                ssd1306_text(110, 10, "R");
                ssd1306_text(110, 20, "I");
                ssd1306_text(110, 30, "G");
                ssd1306_text(110, 40, "H");
                ssd1306_text(110, 50, "T");

                ssd1306_text(0, 20, "+");
                ssd1306_text(30, 20, "E");
                ssd1306_text(60, 20, "L");
                ssd1306_text(90, 20, "X");
                ssd1306_line(3, 33, 4, 33);
                ssd1306_line(3, 34, 4, 34);
                ssd1306_text(30, 30, "R");
                ssd1306_text(60, 30, "S");
                ssd1306_text(90, 30, "P");
                ssd1306_text(0, 40, "-");
                ssd1306_text(30, 40, ".");
                ssd1306_text(60, 40, "C");
                ssd1306_text(90, 40, "F");
                ssd1306_text(0, 50, "/");
                ssd1306_text(30, 50, "()");
                ssd1306_text(60, 50, "T");
                ssd1306_text(90, 50, "A");
            }

            if (start == true) {
                ssd1306_text(0, 0, "HACKERCALC");
                ssd1306_text(90, 0, "V5.0");
                ssd1306_text(0, 20, ".-... NOTES");
                ssd1306_text(0, 30, "..-.. HELP");
                ssd1306_text(0, 40, "...-. FORMULAS");
                ssd1306_text(0, 50, ".-.-. SECRET");
            }

            if (help == true) {

                ssd1306_clear();

                if (question == 0) {
                    ssd1306_text(0, 0, "HACKERCALC HELP DESK");
                    ssd1306_text(0, 20, "TL = BUTTONS?");
                    ssd1306_text(0, 30, "TR = OPERATIONS?");
                    ssd1306_text(0, 40, "BL = OTHER?");
                    ssd1306_text(0, 50, "BR TO EXIT");
                }
                if (question == 20) {
                    ssd1306_text(0, 0, "BUTTONS");
                    ssd1306_text(0, 20, "TOP LEFT = MORSE");
                    ssd1306_text(0, 30, "TOP RIGHT = OPERATION");
                    ssd1306_text(0, 40, "BOTTOM LEFT = EXECUTE");
                    ssd1306_text(0, 50, "BOTTOM LEFT = CLEAR");
                }
                if (question == 21) {
                    ssd1306_text(0, 0, "OPERATIONS");
                    ssd1306_text(0, 20, "INPUT AN OPERATION");
                    ssd1306_text(0, 30, "TO LEARN MORE");
                }
                if (question == 22) {
                    ssd1306_text(0, 0, "HACKERCALC V5.0");
                    ssd1306_text(0, 20, "MADE BY LEROY LU");
                    ssd1306_text(0, 30, "FOR ANY QUESTIONS");
                    ssd1306_text(0, 40, "OR PRETTY GIRLS");
                    ssd1306_text(0, 50, "CALL +1 657-357-4455");
                }

                if (question == 1) {
                    ssd1306_text(0, 0, "ADDITION");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "+");
                    ssd1306_text(0, 30, "Y + Z RESULTS IN THE");
                    ssd1306_text(0, 40, "SUM OF TWO VARIABLES");
                    ssd1306_text(0, 50, "Y AND Z");
                }
                if (question == 2) {
                    ssd1306_text(0, 0, "MULTIPLICATION");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_line(102, 18, 103, 18);
                    ssd1306_line(102, 19, 103, 19);
                    ssd1306_text(0, 30, "Y   Z RESUTLS IN THE");
                    ssd1306_line(14, 32, 15, 32);
                    ssd1306_line(14, 33, 15, 33);
                    ssd1306_text(0, 40, "PRODUCT OF TWO");
                    ssd1306_text(0, 50, "VARIABLES Y AND Z");
                }
                if (question == 3) {
                    ssd1306_text(0, 0, "SUBTRACTION");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "-");
                    ssd1306_text(0, 30, "Y - Z RESULTS IN THE");
                    ssd1306_text(0, 40, "DIFFERENCE OF TWO");
                    ssd1306_text(0, 50, "VARIABLES Y AND Z");
                }
                if (question == 4) {
                    ssd1306_text(0, 0, "DIVISION");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "/");
                    ssd1306_text(0, 30, "Y / Z RESULTS IN THE");
                    ssd1306_text(0, 40, "QUOTIENT OF TWO");
                    ssd1306_text(0, 50, "VARIABLES Y AND Z");
                }
                if (question == 5) {
                    ssd1306_text(0, 0, "EXPONENTIATION");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "E");
                    ssd1306_text(0, 30, "YEZ RESULTS IN");
                    ssd1306_text(0, 40, "VARIABLE Y TO THE");
                    ssd1306_text(0, 50, "POWER OF Z");
                }
                if (question == 6) {
                    ssd1306_text(0, 0, "RADICALS");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "R");
                    ssd1306_text(0, 30, "YRZ RESULTS IN");
                    ssd1306_text(0, 40, "VARIABLE Y TO THE");
                    ssd1306_text(0, 50, "ROOT OF Z");
                }
                if (question == 7) {
                    ssd1306_text(0, 0, "DECIMALS");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, ".");
                    ssd1306_text(0, 30, "Y.Z RESULTS IN Y PLUS");
                    ssd1306_text(0, 40, "BASE 10 EXTENSIONS");
                    ssd1306_text(0, 50, "USING Z");
                }
                if (question == 8) {
                    ssd1306_text(0, 0, "PARENTHESIS");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "()");
                    ssd1306_text(0, 30, "(Y + Z) RESULTS IN");
                    ssd1306_text(0, 40, "THE PRIORITY OF");
                    ssd1306_text(0, 50, "COMPUTING Y + Z");
                }
                if (question == 9) {
                    ssd1306_text(0, 0, "LOGARITHMS");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "L");
                    ssd1306_text(0, 30, "LY RESULTS IN");
                    ssd1306_text(0, 40, "LOG BASE 10 OF Y");
                    ssd1306_text(0, 50, "REFER TO LOG OF BASE");
                }
                if (question == 10) {
                    ssd1306_text(0, 0, "SINE");
                    ssd1306_text(0, 16, "RESPRESENTED BY");
                    ssd1306_text(100, 16, "S");
                    ssd1306_text(0, 30, "SY RESULTS IN");
                    ssd1306_text(0, 40, "THE SINE OF Y");
                }
                if (question == 11) {
                    ssd1306_text(0, 0, "COSINE");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "C");
                    ssd1306_text(0, 30, "CY RESULTS IN");
                    ssd1306_text(0, 40, "THE COSINE OF Y");
                }
                if (question == 12) {
                    ssd1306_text(0, 0, "TANGENT");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "T");
                    ssd1306_text(0, 30, "TY RESULTS IN");
                    ssd1306_text(0, 40, "THE TANGENT OF Y");
                }
                if (question == 13) {
                    ssd1306_text(0, 0, "VARIABLE");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "X");
                    ssd1306_text(0, 30, "X RESULTS IN A");
                    ssd1306_text(0, 40, "GRAPH Y = X, USE");
                    ssd1306_text(0, 50, "AFTER COEFFICIENTS");
                }
                if (question == 14) {
                    ssd1306_text(0, 0, "PI");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "P");
                    ssd1306_text(0, 30, "P RESULTS IN 3.14");
                    ssd1306_text(0, 40, "IN ITS PLACE, USE");
                    ssd1306_text(0, 50, "AFTER COEFFICIENTS");
                }
                if (question == 15) {
                    ssd1306_text(0, 0, "FACTORIAL");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "F");
                    ssd1306_text(0, 30, "YF RESULTS IN THE");
                    ssd1306_text(0, 40, "PRODUCT OF Y AND ALL");
                    ssd1306_text(0, 50, "SMALLER INTEGERS > 0");
                }
                if (question == 16) {
                    ssd1306_text(0, 0, "ANSWER");
                    ssd1306_text(0, 16, "REPRESENTED BY");
                    ssd1306_text(100, 16, "A");
                    ssd1306_text(0, 30, "A REPRESENTS THE");
                    ssd1306_text(0, 40, "PREVIOUS ANSWER, USE");
                    ssd1306_text(0, 50, "AFTER COEFFICIENTS");
                }
            }

            if (formulas == true) {

                ssd1306_clear();

                if (set == 0) {
                    ssd1306_text(0, 0, "PYTHAGOREAM THEOREM");
                    ssd1306_text(0, 16, "AE2 + BE2 = CE2");
                    ssd1306_line(50, 30, 50, 50);
                    ssd1306_line(50, 50, 78, 50);
                    ssd1306_line(78, 50, 50, 30);
                    ssd1306_text(40, 37, "A");
                    ssd1306_text(60, 53, "B");
                    ssd1306_text(65, 32, "C");
                }

                if (set == 2) {
                    ssd1306_text(0, 0, "DIFFERENCE OF SQUARES");
                    ssd1306_text(0, 16, "AE2 - BE2 = ");
                    ssd1306_text(0, 26, "(A + B)(A - B)");
                }

                if (set == 3) {
                    ssd1306_text(0, 0, "SQUARE OF SUM");
                    ssd1306_text(0, 16, "(A + B)E2 =");
                    ssd1306_text(0, 26, "AE2 + BE2 + 2AB");
                }

                if (set == 4) {
                    set = 0;
                }
            }

            ssd1306_show(i2c0, OLED_ADDR);

        }

        displayChange = false;
        execute = false;
        graph = false;
        start = false;
        notes = false;

    }
}
