#include <iostream>
using namespace std;

bool NAND(bool a, bool b)
{
    return !(a && b);
}

bool OR(bool a, bool b)
{
    return NAND(NAND(a, a), NAND(b, b));
}
bool AND(bool a, bool b)
{
    return NAND(NAND(a, b), NAND(a, b));
}
bool NOT(bool a)
{
    return NAND(a, a);
}
bool XOR(bool a, bool b)
{
    return NAND(NAND(a, NAND(a, b)), NAND(b, NAND(a, b)));
}
bool NOR(bool a, bool b)
{
    return NAND(NAND(NAND(a, a), NAND(b, b)), NAND(NAND(a, a), NAND(b, b)));
}
void HalfAdder(bool a, bool b, bool &summ, bool &carry)
{
    summ = XOR(a, b);
    carry = AND(a, b);
}
void FullAdder(bool a, bool b, bool &summ, bool &carryOut, bool carryIn)
{
    bool part1, part2, sum1;
    HalfAdder(a, b, sum1, part1);
    HalfAdder(sum1, carryIn, summ, part2);
    carryOut = OR(part1, part2);
}
bool MUX4X1(bool a, bool b, bool c, bool d, bool M0, bool M1)
{
    bool temp1 = AND(AND(a, NOT(M0)), NOT(M1));
    bool temp2 = AND(AND(b, M0), NOT(M1));
    bool temp3 = AND(AND(c, NOT(M0)), M1);
    bool temp4 = AND(AND(d, M0), M1);

    return OR(OR(temp1, temp2), OR(temp3, temp4));
}
void ALU1bit(bool x, bool y, bool ENA, bool ENB, bool M0, bool M1, bool carryIn, bool &Out, bool &carryOut)
{
    x = AND(x, ENA);
    y = AND(y, ENB);

    bool sum;
    FullAdder(x, y, sum, carryOut, carryIn);

    Out = MUX4X1(XOR(x, y), OR(x, y), NOT(y), sum, M0, M1);
}
void Decoder3X8(bool b[3], bool a[8])
{
    a[0] = AND(AND(NOT(b[0]), NOT(b[1])), NOT(b[2])); // 000
    a[1] = AND(AND(NOT(b[0]), NOT(b[1])), b[2]);      // 001
    a[2] = AND(AND(NOT(b[0]), b[1]), NOT(b[2]));      // 010
    a[3] = AND(AND(NOT(b[0]), b[1]), b[2]);           // 011
    a[4] = AND(AND(b[0], NOT(b[1])), NOT(b[2]));      // 100
    a[5] = AND(AND(b[0], NOT(b[1])), b[2]);           // 101
    a[6] = AND(AND(b[0], b[1]), NOT(b[2]));           // 110
    a[7] = AND(AND(b[0], b[1]), b[2]);                // 111
}
void shifter(bool A[8], bool C, bool S[8])
{
    // 7 - pirmasis bitas, 0 - paskutinis
    // C - kontroles bitas
    // 1 - desine 0 - i kaire
    S[7] = AND(A[6], C);                        // pirmas bitas
    S[6] = OR(AND(A[5], C), AND(A[7], NOT(C))); // antrasis bitas
    S[5] = OR(AND(A[4], C), AND(A[6], NOT(C))); // treciasis bitas
    S[4] = OR(AND(A[3], C), AND(A[5], NOT(C))); // ketvirtasis bitas
    S[3] = OR(AND(A[2], C), AND(A[4], NOT(C))); // penktasis bitas
    S[2] = OR(AND(A[1], C), AND(A[3], NOT(C))); // sestasis bitas
    S[1] = OR(AND(A[0], C), AND(A[2], NOT(C))); // septintasis bitas
    S[0] = AND(A[1], NOT(C));                   // astuntasis bitas
}
void ALU8bit(bool A[8], bool B[8], bool D[3], bool cntrl, bool Out[8], bool &cflag, bool &F)
{
    bool Dec[8];
    Decoder3X8(D, Dec);
    if (Dec[0]) // 000
    {
        cout << "Nėra operacijos.";
    }
    if (Dec[1]) // 001  A==B
    {
        cout << "A == B" << endl;
        bool diff[8];
        for (int i = 7; i >= 0; i--)
        {
            bool c;
            ALU1bit(A[i], B[i], 1, 1, 0, 0, 0, diff[i], c); // XOR operacija
        }
        F = NOR(OR(OR(diff[0], diff[1]), OR(diff[2], diff[3])), OR(OR(diff[4], diff[5]), OR(diff[6], diff[7])));
    }
    if (Dec[2]) // 010
    {
        cout << "Nėra operacijos.";
    }
    if (Dec[3]) // 011
    {
        cout << "A - B" << endl;
        bool Binv[8];   // ~B
        bool carry = 0; // pradinis carry

        // Invertacija per ALUT1BIT
        for (int i = 7; i >= 0; i--)
        {
            bool c;
            ALU1bit(0, B[i], 0, 1, 0, 1, carry, Binv[i], c); // M0=0, M1=1 NOT(B[i])
        }

        // ~B + 1
        for (int i = 7; i >= 0; i--)
        {
            ALU1bit(0, Binv[i], 0, 1, 0, 1, 0, Binv[i], carry); // NOT B operacija
            if (Binv[i])
                break;
        }

        // Sum
        carry = 0;
        for (int i = 7; i >= 0; i--)
        {
            bool c;
            ALU1bit(A[i], Binv[i], 1, 1, 1, 1, carry, Out[i], c); // M0=1, M1=1 SUM
            carry = c;
        }
        cflag = NOT(carry); // paskutinis carry overflow
    }
    if (Dec[4]) // 100
    {
        cout << "Nėra operacijos.";
    }
    if (Dec[5]) // 101
    {
        cout << "SHIFT" << endl;

        shifter(A, cntrl, Out);
    }
    if (Dec[6]) // 110
    {
        cout << "A + B" << endl;

        bool carry = 0;

        for (int i = 7; i >= 0; i--)
        {
            ALU1bit(A[i], B[i], 1, 1, 1, 1, carry, Out[i], carry);
        }

        cflag = carry;
    }
    if (Dec[7]) // 111
    {
        cout << "A * B" << endl;
        bool S[8] = {0, 0, 0, 0, 0, 0, 0, 0};

        bool Atemp[8];
        bool Btemp[8];

        for (int i = 0; i < 8; i++)
        {
            Atemp[i] = A[i];
            Btemp[i] = B[i];
        }

        bool temp[8] = {0, 0, 0, 0, 0, 0, 0, 0};

        bool D[3] = {0, 0, 1}; // A == B
        ALU8bit(temp, Btemp, D, 0, Out, cflag, F);
        while (!F)
        {
            ALU8bit(temp, Btemp, D, 0, Out, cflag, F);
            if (Btemp[7]) // B == 1?
            {
                bool carry = 0;

                for (int i = 7; i >= 0; i--)
                {
                    bool sum;
                    ALU1bit(S[i], Atemp[i], 1, 1, 1, 1, carry, sum, carry);
                    S[i] = sum;
                    cflag = OR(cflag, carry);
                }
            }

            bool tempB[8];
            shifter(Btemp, 1, tempB); // B >> 1

            for (int i = 0; i < 8; i++)
                Btemp[i] = tempB[i];
            shifter(Atemp, 0, temp); // A << 1

            bool tempA[8];
            for (int i = 0; i < 8; i++)
            {
                Atemp[i] = temp[i];
            }
        }

        for (int i = 0; i < 8; i++)
            Out[i] = S[i];
    }
}
void print8bit(bool X[8])
{
    for (int i = 0; i < 8; i++)
        cout << X[i];
    cout << endl;
}
int main()
{
    bool A[8], B[8], O[8], D[3], F, carry;

    // TEST 1: AND operacija
    cout << "TEST 1: AND operacija\n";
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            cout << i << " AND " << j << " = " << AND(i, j) << endl;
        }
    }
    cout << endl;

    // TEST 2: OR operacija
    cout << "TEST 2: OR operacija\n";
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            cout << i << " OR " << j << " = " << OR(i, j) << endl;
        }
    }
    cout << endl;

    // TEST 3: XOR operacija
    cout << "TEST 3: XOR operacija\n";
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            cout << i << " XOR " << j << " = " << XOR(i, j) << endl;
        }
    }
    cout << endl;

    // TEST 4: NOT operacija
    cout << "TEST 4: NOT operacija\n";
    for (int i = 0; i < 2; i++)
    {
        cout << "NOT " << i << " = " << NOT(i) << endl;
    }
    cout << endl;

    // TEST 5: HalfAdder ir FullAdder
    cout << "TEST 5: HalfAdder\n";
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            bool sum, carry;
            HalfAdder(i, j, sum, carry);
            cout << i << " + " << j << " => SUM: " << sum << " CARRY: " << carry << endl;
        }
    }
    cout << endl;

    cout << "TEST 6: FullAdder\n";
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            for (int c = 0; c < 2; c++)
            {
                bool sum, carry;
                FullAdder(i, j, sum, carry, c);
                cout << i << " + " << j << " + " << c << " => SUM: " << sum << " CARRY: " << carry << endl;
            }
        }
    }
    cout << endl;

    cout << "TEST 7: ALU8bit testai\n";

    bool testAs[6][8] = {
        {0, 0, 0, 0, 0, 0, 0, 0}, // 0
        {0, 1, 0, 1, 0, 1, 0, 1}, // 170
        {1, 1, 1, 1, 1, 1, 1, 1}, // 255
        {1, 0, 0, 0, 0, 0, 0, 0}, // 1
        {0, 0, 0, 0, 1, 0, 0, 0}, // 16
        {1, 1, 0, 0, 1, 1, 0, 0}  // 51
    };

    bool testBs[6][8] = {
        {0, 0, 0, 0, 0, 0, 0, 0}, // 0
        {1, 0, 1, 0, 1, 0, 1, 0}, // 85
        {1, 0, 1, 1, 0, 0, 1, 1}, // 205
        {0, 0, 0, 0, 0, 0, 1, 0}, // 2
        {0, 0, 0, 0, 0, 0, 0, 1}, // 128
        {0, 1, 1, 0, 0, 1, 1, 0}  // 102
    };

    // ADD operacija (110)
    D[0] = 1;
    D[1] = 1;
    D[2] = 0;
    cout << "\nADD OPERACIJA\n";
    for (int t = 0; t < 6; t++)
    {
        carry = 0;
        cout << "A: ";
        print8bit(testAs[t]);
        cout << "B: ";
        print8bit(testBs[t]);
        ALU8bit(testAs[t], testBs[t], D, 0, O, carry, F);
        cout << "SUM: ";
        print8bit(O);
        cout << "Carry: " << carry << "\n";
    }

    // SUB operacija (011)
    D[0] = 0;
    D[1] = 1;
    D[2] = 1;
    cout << "\nSUB OPERACIJA (A-B)\n";
    for (int t = 0; t < 6; t++)
    {
        carry = 0;
        cout << "A: ";
        print8bit(testAs[t]);
        cout << "B: ";
        print8bit(testBs[t]);
        ALU8bit(testAs[t], testBs[t], D, 0, O, carry, F);
        cout << "A-B: ";
        print8bit(O);
        cout << "Carry: " << carry << "\n";
    }

    // SHIFT operacija (101)
    D[0] = 1;
    D[1] = 0;
    D[2] = 1;
    cout << "\nSHIFT OPERACIJA\n";
    for (int t = 0; t < 6; t++)
    {
        cout << "A: ";
        print8bit(testAs[t]);
        ALU8bit(testAs[t], testBs[t], D, 1, O, carry, F); // >> 1
        cout << "A >> 1: ";
        print8bit(O);
        ALU8bit(testAs[t], testBs[t], D, 0, O, carry, F); // << 1
        cout << "A << 1: ";
        print8bit(O);
    }

    // MULT operacija (111)
    D[0] = 1;
    D[1] = 1;
    D[2] = 1;
    cout << "\nMULT OPERACIJA (A*B)\n";
    for (int t = 0; t < 6; t++)
    {
        cout << "A: ";
        print8bit(testAs[t]);
        cout << "B: ";
        print8bit(testBs[t]);
        ALU8bit(testAs[t], testBs[t], D, 0, O, carry, F);
        cout << "MULT result: ";
        print8bit(O);
        cout << "Carry: " << carry << "\n";
    }

    // A == B operacija (001)
    D[0] = 0;
    D[1] = 0;
    D[2] = 1;
    cout << "\nPALYGINIMAS A==B\n";
    for (int t = 0; t < 6; t++)
    {
        cout << "A: ";
        print8bit(testAs[t]);
        cout << "B: ";
        print8bit(testBs[t]);
        ALU8bit(testAs[t], testBs[t], D, 0, O, carry, F);
        cout << "A==B flag F: " << F << "\n";
    }
    cout << "\nTEST 8: ADD overflow\n";

    bool A1[8] = {1, 1, 1, 1, 1, 1, 1, 1}; // 255
    bool B1[8] = {0, 0, 0, 0, 0, 0, 0, 1}; // 1

    D[0] = 1;
    D[1] = 1;
    D[2] = 0;

    ALU8bit(A1, B1, D, 0, O, carry, F);

    cout << "A: ";
    print8bit(A1);
    cout << "B: ";
    print8bit(B1);
    cout << "SUM: ";
    print8bit(O);
    cout << "Carry (turi buti 1): " << carry << endl;

    cout << "\nTEST 9: SUB borrow\n";

    bool A2[8] = {0, 0, 0, 0, 0, 0, 0, 1}; // 1
    bool B2[8] = {0, 0, 0, 0, 0, 0, 1, 0}; // 2

    D[0] = 0;
    D[1] = 1;
    D[2] = 1;

    ALU8bit(A2, B2, D, 0, O, carry, F);

    cout << "A: ";
    print8bit(A2);
    cout << "B: ";
    print8bit(B2);
    cout << "A-B: ";
    print8bit(O);
    cout << "Borrow flag (turi buti 1): " << carry << endl;

    cout << "\nTEST 10: SHIFT edge cases\n";

    bool A3[8] = {1, 0, 0, 0, 0, 0, 0, 0};

    D[0] = 1;
    D[1] = 0;
    D[2] = 1;

    cout << "Original: ";
    print8bit(A3);

    ALU8bit(A3, B, D, 1, O, carry, F);
    cout << "Right shift: ";
    print8bit(O);

    ALU8bit(A3, B, D, 0, O, carry, F);
    cout << "Left shift: ";
    print8bit(O);

    cout << "\nTEST 11: MULT su 0\n";

    bool A4[8] = {1, 0, 1, 0, 1, 0, 1, 0};
    bool B4[8] = {0, 0, 0, 0, 0, 0, 0, 0};

    D[0] = 1;
    D[1] = 1;
    D[2] = 1;

    ALU8bit(A4, B4, D, 0, O, carry, F);

    cout << "A: ";
    print8bit(A4);
    cout << "B: ";
    print8bit(B4);
    cout << "Result: ";
    print8bit(O);
    cout << carry;

    cout << "\nTEST 12: MULT overflow\n";

    bool A5[8] = {1, 1, 1, 1, 1, 1, 1, 1};
    bool B5[8] = {0, 0, 0, 0, 0, 0, 1, 0}; // *2

    D[0] = 1;
    D[1] = 1;
    D[2] = 1;

    carry = 0;

    ALU8bit(A5, B5, D, 0, O, carry, F);

    cout << "A: ";
    print8bit(A5);
    cout << "B: ";
    print8bit(B5);
    cout << "Result: ";
    print8bit(O);
    cout << "Overflow carry: " << carry << endl;

    cout << "\nTEST 13: Equality edge cases\n";

    bool A6[8] = {1, 0, 1, 0, 1, 0, 1, 0};
    bool B6[8] = {1, 0, 1, 0, 1, 0, 1, 0};

    D[0] = 0;
    D[1] = 0;
    D[2] = 1;

    ALU8bit(A6, B6, D, 0, O, carry, F);
    cout << "Equal test (turi buti 1): " << F << endl;

    B6[7] = 1;

    ALU8bit(A6, B6, D, 0, O, carry, F);
    cout << "Not equal test (turi buti 0): " << F << endl;

    cout << "\nTEST: MULT overflow\n";

    bool A7[8] = {0, 0, 1, 0, 0, 1, 0, 0};
    bool B7[8] = {0, 0, 0, 0, 0, 0, 0, 1}; // *2

    D[0] = 1;
    D[1] = 1;
    D[2] = 1;

    carry = 0;

    ALU8bit(A7, B7, D, 0, O, carry, F);

    cout << "A: ";
    print8bit(A7);
    cout << "B: ";
    print8bit(B7);
    cout << "Result: ";
    print8bit(O);
    cout << "Overflow carry: " << carry << endl;

    return 0;
}