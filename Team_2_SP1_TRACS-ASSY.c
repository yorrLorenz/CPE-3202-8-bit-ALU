#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ADD_SIZE 2048
#define IO_SIZE 32
#define BYTE_SIZE 8
#define BYTE_WEIGHT 256

/* 
CPE3202 - Computer Organization and Architecture
Group 3 TTh 4:30 - 7:30 PM
Team 2: 
Roy Lorenz Cardenas, 
Dinzil Conejos, 
Jevana Cielo Linga, 
Ma. Jullianna Maravillas 

Program Version 7.0
*/

int dataMemory[ADD_SIZE];
int MainMemoryArr[ADD_SIZE];

unsigned char FLAGS;
unsigned char ioData[IO_SIZE];

int BUS, ADDR, CONTROL, Memory;

void initMemory(void);
void printHex(int data, unsigned char data_width);
void MainMemory(void);
void IOMemory(void);
void SevenSegment(int IO_AR);
int  CU(void);
int  ALU(void);
void InputSim(void);
unsigned char twosComp(unsigned char data);

long A1[32], A2[32], A3[32], A4[32], A5[32], A6[32], A7[32], A8[32];
long B1[32], B2[32], B3[32], B4[32], B5[32], B6[32], B7[32], B8[32];

int IOM = 0, RW = 0, OE = 0;

void printHex(int data, unsigned char data_width) {
    if (data_width == BYTE_SIZE) {
        printf("0x%02X", data & 0xFF);
    } else {
        printf("0x%04X", data & 0xFFFF);
    }
}



void initMemory(void){
    int memAdd, memData;
    
    IOM = 1; 
    RW = 1; 
    OE = 1;

    for(memAdd=BYTE_SIZE; memAdd<ADD_SIZE; memAdd++){
        memData = rand() % BYTE_WEIGHT;
        ADDR = memAdd; 
        BUS = memData; 
        MainMemory();
    }

    /*
    ADDR=0x000; BUS=0x30; MainMemory();   ADDR=0x001; BUS=0x15; MainMemory();   // WB 0x15
    ADDR=0x002; BUS=0x0C; MainMemory();   ADDR=0x003; BUS=0x00; MainMemory();   // WM 0x400
    ADDR=0x004; BUS=0x30; MainMemory();   ADDR=0x005; BUS=0x05; MainMemory();   // WB 0x05
    ADDR=0x006; BUS=0x48; MainMemory();   ADDR=0x007; BUS=0x00; MainMemory();   // WACC
    ADDR=0x008; BUS=0x30; MainMemory();   ADDR=0x009; BUS=0x08; MainMemory();   // WB 0x08
    ADDR=0x00A; BUS=0xF0; MainMemory();   ADDR=0x00B; BUS=0x00; MainMemory();   // ADD
    ADDR=0x00C; BUS=0x14; MainMemory();   ADDR=0x00D; BUS=0x00; MainMemory();   // RM 0x400
    ADDR=0x00E; BUS=0xD8; MainMemory();   ADDR=0x00F; BUS=0x00; MainMemory();   // MUL
    ADDR=0x010; BUS=0x58; MainMemory();   ADDR=0x011; BUS=0x00; MainMemory();   // RACC
    ADDR=0x012; BUS=0x0C; MainMemory();   ADDR=0x013; BUS=0x01; MainMemory();   // WM 0x401
    ADDR=0x014; BUS=0x38; MainMemory();   ADDR=0x015; BUS=0x0B; MainMemory();   // WIB 0x0B
    ADDR=0x016; BUS=0x28; MainMemory();   ADDR=0x017; BUS=0x00; MainMemory();   // WIO 0x000
    ADDR=0x018; BUS=0x30; MainMemory();   ADDR=0x019; BUS=0x10; MainMemory();   // WB 0x10
    ADDR=0x01A; BUS=0xE8; MainMemory();   ADDR=0x01B; BUS=0x00; MainMemory();   // SUB
    ADDR=0x01C; BUS=0x58; MainMemory();   ADDR=0x01D; BUS=0x00; MainMemory();   // RACC
    ADDR=0x01E; BUS=0x28; MainMemory();   ADDR=0x01F; BUS=0x01; MainMemory();   // WIO 0x001
    ADDR=0x020; BUS=0xB0; MainMemory();   ADDR=0x021; BUS=0x00; MainMemory();   // SHL
    ADDR=0x022; BUS=0xB0; MainMemory();   ADDR=0x023; BUS=0x00; MainMemory();   // SHL
    ADDR=0x024; BUS=0x14; MainMemory();   ADDR=0x025; BUS=0x01; MainMemory();   // RM 0x401
    ADDR=0x026; BUS=0xA8; MainMemory();   ADDR=0x027; BUS=0x00; MainMemory();   // SHR
    ADDR=0x028; BUS=0xC8; MainMemory();   ADDR=0x029; BUS=0x00; MainMemory();   // OR
    ADDR=0x02A; BUS=0xC0; MainMemory();   ADDR=0x02B; BUS=0x00; MainMemory();   // NOT
    ADDR=0x02C; BUS=0x20; MainMemory();   ADDR=0x02D; BUS=0x1F; MainMemory();   // RIO 0x01F
    ADDR=0x02E; BUS=0x70; MainMemory();   ADDR=0x02F; BUS=0x00; MainMemory();   // SWAP
    ADDR=0x030; BUS=0xB8; MainMemory();   ADDR=0x031; BUS=0x00; MainMemory();   // XOR
    ADDR=0x032; BUS=0x30; MainMemory();   ADDR=0x033; BUS=0xFF; MainMemory();   // WB 0xFF
    ADDR=0x034; BUS=0xD0; MainMemory();   ADDR=0x035; BUS=0x00; MainMemory();   // AND
    ADDR=0x036; BUS=0x14; MainMemory();   ADDR=0x037; BUS=0x01; MainMemory();   // RM 0x401
    ADDR=0x038; BUS=0xA0; MainMemory();   ADDR=0x039; BUS=0x3C; MainMemory();   // BRE 0x03C
    ADDR=0x03A; BUS=0x30; MainMemory();   ADDR=0x03B; BUS=0x2E; MainMemory();   // WB 0x2E
    ADDR=0x03C; BUS=0x90; MainMemory();   ADDR=0x03D; BUS=0x42; MainMemory();   // BRGT 0x042
    ADDR=0x03E; BUS=0xD0; MainMemory();   ADDR=0x03F; BUS=0x00; MainMemory();   // AND
    ADDR=0x040; BUS=0x88; MainMemory();   ADDR=0x041; BUS=0x46; MainMemory();   // BRLT 0x046
    ADDR=0x042; BUS=0x30; MainMemory();   ADDR=0x043; BUS=0x00; MainMemory();   // WB 0x00 (unreachable)
    ADDR=0x044; BUS=0x48; MainMemory();   ADDR=0x045; BUS=0x00; MainMemory();   // WACC   (unreachable)
    ADDR=0x046; BUS=0x30; MainMemory();   ADDR=0x047; BUS=0x03; MainMemory();   // WB 0x03
    ADDR=0x048; BUS=0x48; MainMemory();   ADDR=0x049; BUS=0x00; MainMemory();   // WACC
    ADDR=0x04A; BUS=0x30; MainMemory();   ADDR=0x04B; BUS=0x00; MainMemory();   // WB 0x00 (loop top)
    ADDR=0x04C; BUS=0xA0; MainMemory();   ADDR=0x04D; BUS=0x54; MainMemory();   // BRE 0x054
    ADDR=0x04E; BUS=0x30; MainMemory();   ADDR=0x04F; BUS=0x01; MainMemory();   // WB 0x01
    ADDR=0x050; BUS=0xE8; MainMemory();   ADDR=0x051; BUS=0x00; MainMemory();   // SUB
    ADDR=0x052; BUS=0x18; MainMemory();   ADDR=0x053; BUS=0x4A; MainMemory();   // BR 0x04A
    ADDR=0x054; BUS=0xF8; MainMemory();   ADDR=0x055; BUS=0x00; MainMemory();
    */
}

void writeBitToChip(long *chip, int col, int row, int bit){
    long mask;
    mask = 1L << col;

    if(bit == 1)
        chip[row] = chip[row] | mask;
    else
        chip[row] = chip[row] & ~mask;
}

int readBitFromChip(long *chip, int col, int row){
    long temp = chip[row] >> col;
    return (int)(temp & 0x01);
}

void MainMemory(void){
    int col, row, cs, i, bit;
    unsigned char data;
    long *groupA[8]={A1, A2, A3, A4, A5, A6, A7, A8};
    long *groupB[8]={B1, B2, B3, B4, B5, B6, B7, B8};

    if(IOM == 1){
        col = ADDR & 0x001F;
        row = (ADDR >> 5) & 0x001F;
        cs  = ADDR >> 10;

        if(RW == 0 && OE == 1){           // read
            data = 0;
            for(i = 0; i < 8; i++){
                if(cs == 0){ 
                    bit = readBitFromChip(groupA[i], col, row);
                }else{      
                    bit = readBitFromChip(groupB[i], col, row);
                }
                data |= (bit << i);
            }
            BUS = data;
        } else if(RW == 1 && OE == 1){    // write
            data = (unsigned char)(BUS & 0xFF);
            for(i = 0; i < 8; i++){
                bit = (data >> i) & 0x01;
                if(cs==0){ 
                    writeBitToChip(groupA[i], col, row, bit);
                }else{      
                    writeBitToChip(groupB[i], col, row, bit);
                }
            }
        }
    }
}

void IOMemory(void){
    if(OE){
        if(RW && !IOM){
            if(ADDR >= 0x000 && ADDR <= 0x00F){ // check the address if valid
                ioData[ADDR] = BUS;
            }
        }else{
            if(ADDR >= 0x010 && ADDR <= 0x01F){ // check the address if valid
            BUS = ioData[ADDR];
            }
        }
    }
}

void InputSim(void)
{
    unsigned char data;
    for(int i = 7; i >= 0; i--){
    data = ioData[ADDR];
    data = data >> i;
    data = data & 0x01;
    data = data << (7 - i);
    ioData[0x01F] = ioData[0x01F] | data;
    }
}

/*
void SevenSegment(int IO_AR){

    if(ioData[IO_AR] == 0x01)
    {
    printf(" X\n");
    printf(" X\n");
    printf(" X\n");
    printf(" X\n");
    printf(" X\n");
    printf(" X\n");
    printf(" X\n");
    }
    else if(ioData[IO_AR] == 0x02)
    {
    printf(" XXXXX\n");
    printf("     X\n");
    printf("     X\n");
    printf(" XXXXX\n");
    printf(" X \n");
    printf(" X \n");
    printf(" XXXXX\n");
    }
    else if(ioData[IO_AR] == 0x03)
    {
    printf(" XXXXX\n");
    printf("     X\n");
    printf("     X\n");
    printf(" XXXXX\n");
    printf("     X\n");
    printf("     X\n");
    printf(" XXXXX\n");
    }
    else if(ioData[IO_AR] == 0x04)
    {
    printf(" X   X\n");
    printf(" X   X\n");
    printf(" X   X\n");
    printf(" XXXXX\n");
    printf("     X\n");
    printf("     X\n");
    printf("     X\n");
    }
    else if(ioData[IO_AR] == 0x05)
    {
    printf(" XXXXX\n");
    printf(" X \n");
    printf(" X \n");
    printf(" XXXXX\n");
    printf("     X\n");
    printf("     X\n");
    printf(" XXXXX\n");
    }
    else if(ioData[IO_AR] == 0x06)
    {
    printf(" XXXXX\n");
    printf(" X \n");
    printf(" X \n");
    printf(" XXXXX\n");
    printf(" X   X\n");
    printf(" X   X\n");
    printf(" XXXXX\n");
    }
    else if(ioData[IO_AR] == 0x07)
    {
    printf(" XXXXX\n");
    printf("     X\n");
    printf("     X\n");
    printf("     X\n");
    printf("     X\n");
    printf("     X\n");
    printf("     X\n");
    }
    else if(ioData[IO_AR] == 0x08)
    {
    printf(" XXXXX\n");
    printf(" X   X\n");
    printf(" X   X\n");
    printf(" XXXXX\n");
    printf(" X   X\n");
    printf(" X   X\n");
    printf(" XXXXX\n");
    }
    else if(ioData[IO_AR] == 0x09)
    {
    printf(" XXXXX\n");
    printf(" X   X\n");
    printf(" X   X\n");
    printf(" XXXXX\n");
    printf("     X\n");
    printf("     X\n");
    printf(" XXXXX\n");
    }
    else if(ioData[IO_AR] == 0x00)
    {
    printf(" XXXXX\n");
    printf(" X   X\n");
    printf(" X   X\n");
    printf(" X   X\n");
    printf(" X   X\n");
    printf(" X   X\n");
    printf(" XXXXX\n");
    }
}
    */

unsigned char twosComp(unsigned char data)
{
    return (~data) + 1;
}

int ALU(void){
    static int ACC = 0;
    unsigned char comp2, result;
    unsigned char operand1 = ACC;
    unsigned char operand2 = BUS;

    if(CONTROL == 0x1E){           // ADD
        unsigned int sum = (unsigned int)operand1 + (unsigned int)operand2;
        result = (unsigned char)(sum & 0xFF);
        if(sum > 0xFF){
            FLAGS |= 0x02; 
        }else{ 
            FLAGS &= 0xFD;            // CF
        }
        if((operand1 & 0x80) == (operand2 & 0x80) && (result & 0x80) != (operand1 & 0x80)){
            FLAGS |= 0x80; 
        }else{ 
            FLAGS &= 0x7F;                       // OF
        }
        if(result == 0){
            FLAGS |= 0x01; 
        }else{ 
            FLAGS &= 0xFE;             // ZF
        }
        if(result & 0x80){ 
            FLAGS |= 0x04; 
        }else{ FLAGS &= 0xFB;         // SF
        }
        ACC = result;
       // printf("Operation = ADD\n");

    } else if(CONTROL == 0x1D){    // SUB
        comp2 = twosComp(operand2);
        result = (unsigned char)((unsigned int)operand1 + (unsigned int)comp2);
        if(operand1 < operand2){
            FLAGS |= 0x02; 
        }else{ 
            FLAGS &= 0xFD;
        }
        if((operand1 & 0x80) == (comp2 & 0x80) && (result & 0x80) != (operand1 & 0x80)){
            FLAGS |= 0x80; 
        }else{ 
            FLAGS &= 0x7F;
        }
        if(result == 0){ 
            FLAGS |= 0x01; 
        }else{ 
            FLAGS &= 0xFE;
        }
        if(result & 0x80){ 
            FLAGS |= 0x04; 
        }else{ 
            FLAGS &= 0xFB;
        }
        ACC = result;
       // printf("Operation = SUB\n");

    } else if(CONTROL == 0x1B){    // MUL
        unsigned int prod = (unsigned int)operand1 * (unsigned int)operand2;
        result = (unsigned char)(prod & 0xFF);
        if(prod > 0xFF){
            FLAGS |= 0x02; 
        }else{ 
            FLAGS &= 0xFD;            // CF
        }
        if(prod > 0x0FF){
            FLAGS |= 0x80; 
        }else{ 
            FLAGS &= 0x7F;                       // OF
        }
        if(result == 0){
            FLAGS |= 0x01; 
        }else{ 
            FLAGS &= 0xFE;             // ZF
        }
        if(result & 0x80){ 
            FLAGS |= 0x04; 
        }else{ FLAGS &= 0xFB;         // SF
        }
        ACC = result;
       // printf("Operation = MUL\n");

    } else if(CONTROL == 0x1A){    // AND
        ACC = (unsigned int)(operand1 & operand2);
        FLAGS &= 0xFD; FLAGS &= 0x7F;
        if(ACC == 0){ 
            FLAGS |= 0x01; 
        }else{ 
            FLAGS &= 0xFE;
        }
        if((ACC >> 7) & 0x01){ 
            FLAGS |= 0x04;
        }else{ 
            FLAGS &= 0xFB;
        }
       // printf("Operation = AND\n");

    } else if(CONTROL == 0x19){    // OR
        ACC = (unsigned int)(operand1 | operand2);
        FLAGS &= 0xFD; FLAGS &= 0x7F;
        if(ACC == 0){ 
            FLAGS |= 0x01; 
        }else{ 
            FLAGS &= 0xFE;
        }
        if((ACC >> 7) & 0x01){ 
            FLAGS |= 0x04;
        }else{ 
            FLAGS &= 0xFB;
        }
       // printf("Operation = OR\n");

    } else if(CONTROL == 0x18){    // NOT
        ACC = (unsigned int)((~operand1) & 0xFF);
        FLAGS &= 0xFD; FLAGS &= 0x7F;
        if(ACC == 0){ 
            FLAGS |= 0x01; 
        }else{ 
            FLAGS &= 0xFE;
        }
        if((ACC >> 7) & 0x01){ 
            FLAGS |= 0x04;
        }else{ 
            FLAGS &= 0xFB;
        }
      //  printf("Operation = NOT\n");

    } else if(CONTROL == 0x17){    // XOR
        ACC = (unsigned int)(operand1 ^ operand2);
        FLAGS &= 0xFD; FLAGS &= 0x7F;
        if(ACC == 0){ 
            FLAGS |= 0x01; 
        }else{ 
            FLAGS &= 0xFE;
        }
        if((ACC >> 7) & 0x01){ 
            FLAGS |= 0x04;
        }else{ 
            FLAGS &= 0xFB;
        }
       // printf("Operation = XOR\n");

    } else if(CONTROL == 0x16){    // SHL
        if((operand1 >> 7) & 0x01){ 
            FLAGS |= 0x02; 
        }else{ FLAGS &= 0xFD;
        }
        ACC = (unsigned int)((operand1 << 1) & 0xFF);
        FLAGS &= 0x7F;
        if(ACC == 0){ 
            FLAGS |= 0x01; 
        }else{ 
            FLAGS &= 0xFE;
        }
        if((ACC >> 7) & 0x01){ 
            FLAGS |= 0x04;
        }else{ 
            FLAGS &= 0xFB;
        }
       // printf("Operation = SHL\n");

    } else if(CONTROL == 0x15){    // SHR
        if(operand1 & 0x01){ 
            FLAGS |= 0x02; 
        }else{ 
            FLAGS &= 0xFD;
        }
        ACC = (unsigned int)(operand1 >> 1);
        FLAGS &= 0x7F;
        if(ACC == 0){ 
            FLAGS |= 0x01; 
        }else{ 
            FLAGS &= 0xFE;
        }
        if((ACC >> 7) & 0x01){ 
            FLAGS |= 0x04;
        }else{ 
            FLAGS &= 0xFB;
        }
       // printf("Operation = SHR\n");

    } else if(CONTROL == 0x09){    // WACC
        ACC = (unsigned int)operand2;
        //printf("Operation = WAC\n");

    } else if(CONTROL == 0x0B){    // RACC
        BUS = (unsigned char)(ACC & 0xFF);
        //printf("Operation = RACC\n");

    } else if(CONTROL == 0x14 || CONTROL == 0x13 || CONTROL == 0x12 || CONTROL == 0x11){
        comp2 = twosComp(operand2);
        result = (unsigned char)((unsigned int)operand1 + (unsigned int)comp2);
        if(operand1 < operand2)
            FLAGS = FLAGS | 0x02;
        else
            FLAGS = FLAGS & 0xFD;

        // ZF
        if(result == 0)
            FLAGS = FLAGS | 0x01;
        else
            FLAGS = FLAGS & 0xFE;

        // SF: tied to borrow for unsigned compare (ACC < BUS)
        if(operand1 < operand2)
            FLAGS = FLAGS | 0x04;
        else
            FLAGS = FLAGS & 0xFB;

        // OF: tied to borrow as well in this unsigned scheme
        if(operand1 < operand2)
            FLAGS = FLAGS | 0x80;
        else
            FLAGS = FLAGS & 0x7F;
        ACC = result;
        //printf("Operation = COMPARE (Branch)\n");
    }
    return ACC;
}

int CU(void){
    int PC=0, IR=0, MAR=0, MBR=0, IO_AR=0, IO_BR=0;
    int IO=0, inst_code=0, operand=0, acc_val=0, Fetch;

    while(1){
        //printf("\n***************************");
       // printf("\nPC:"); 
        //printHex(PC, BYTE_SIZE);
        //printf("\nFetching instruction...");

        CONTROL=inst_code; IOM=1; RW=0; OE=1;
        Fetch=1; IO=0; Memory=0;

        ADDR = PC; 
        MainMemory();
        if(Fetch == 1){
            IR = (int)BUS;
            IR = IR << BYTE_SIZE;
            PC++ ;
            ADDR = PC;
        }
        MainMemory();
        if(Fetch == 1){
            IR = IR | BUS;
            PC++;
        }

        //printf("\nIR:"); 
        //printHex(IR, 16);
        inst_code = IR >> 11;
        operand   = IR & 0x07FF;
        //printf("\nInstruction Code:"); 
        //printHex(inst_code, BYTE_SIZE);
       // printf("\nOperand:"); 
       // printHex(operand, 16);

        if(inst_code == 0x01){                            // WM
            //printf("\nInstruction:WM\nWriting data to memory...");
            MAR = operand;
            CONTROL = inst_code; 
            IOM = 1; 
            RW = 1; 
            OE = 1;
            ADDR = MAR; 
            BUS = MBR; 
            MainMemory();
            //printf("\nMBR: "); 
            //printHex(MBR, BYTE_SIZE);

        } else if(inst_code == 0x02){                     // RM
            //printf("\nInstruction:RM\nReading data from memory...");
            CONTROL = inst_code; 
            MAR = operand;
            IOM = 1; 
            RW = 0; 
            OE = 1; 
            ADDR = MAR; 
            MainMemory();
            MBR = BUS & 0xFF;
            //printf("\nMBR: "); 
           // printHex(MBR, BYTE_SIZE);

        } else if(inst_code == 0x03){                     // BR
            //printf("\nInstruction:BR");
            CONTROL = inst_code; 
            PC = operand;
           // printf("\nBranch to "); 
            //printHex(PC, 16);

        } else if(inst_code == 0x04){                     // RIO
            //printf("\nInstruction:RIO\nReading data from I/O buffer...");
            CONTROL = inst_code; 
            IO_AR = operand & 0x1F;
            IO_BR = ioData[IO_AR];
            //printf("\nIOBR: "); 
            //printHex(IO_BR, BYTE_SIZE);

        } else if(inst_code == 0x05){                     // WIO  
            //printf("\nInstruction:WIO\nWriting data to I/O buffer...");
            CONTROL = inst_code;
            IO_AR = operand & 0x1F;
            ioData[IO_AR] = IO_BR;
            ADDR = IO_AR;
            //printf("\n"); 
            //SevenSegment(IO_AR);
            //printf("\nIOBR["); 
            //printHex(IO_AR, BYTE_SIZE);
            //printf("]: ");      
           // printHex(IO_BR, BYTE_SIZE);
            InputSim();                                

        } else if(inst_code == 0x06){                     // WB
            //printf("\nInstruction:WB\nLoading data to MBR...");
            CONTROL = inst_code;
            MBR = (unsigned char)(operand & 0xFF);
            //printf("\nMBR:"); 
           // printHex(MBR, BYTE_SIZE);

        } else if(inst_code == 0x07){                     // WIB
           // printf("\nInstruction:WIB\nLoading data to IOBR...");
            CONTROL = inst_code; 
            IO_BR = (unsigned char)(operand & 0xFF);
           // printf("\nIOBR:"); 
            //printHex(IO_BR, BYTE_SIZE);

        } else if(inst_code == 0x09){                     // WACC
            //printf("\nInstruction:WACC\nLoading BUS to ACC...");
            CONTROL = inst_code;
            BUS = MBR; 
            acc_val = ALU();

        } else if(inst_code == 0x0B){                     // RACC
           // printf("\nInstruction:RACC\nLoading data to BUS...");
            CONTROL = inst_code; 
            acc_val = ALU(); 
            MBR = BUS;
           // printf("\nMBR:"); 
            //printHex(MBR, BYTE_SIZE);

        } else if(inst_code == 0x0E){                     // SWAP
            //printf("\nInstruction:SWAP\nSwapping data of MBR and IOBR...");
            CONTROL = inst_code; 
            acc_val = ALU();
            int tmp = MBR; 
            MBR = IO_BR; 
            IO_BR = tmp;
           // printf("\nMBR:"); 
           // printHex(MBR, BYTE_SIZE);
            //printf("\nIOBR:"); 
            //printHex(IO_BR, BYTE_SIZE);

        } else if(inst_code == 0x14){                     // BRE
            //printf("\nInstruction:BRE\nComparing ACC and BUS...");
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
             if(FLAGS & 0x01){
                PC = operand;
            }
            //printf("\nPC:"); 
           // printHex(PC, 16);

        } else if(inst_code == 0x13){                     // BRNE 
            //printf("\nInstruction:BRNE\nComparing ACC and BUS...");
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
            if(!(FLAGS & 0x01)){
                PC = operand;
            }
           //printf("\nPC:"); 
           // printHex(PC, 16);

        } else if(inst_code == 0x12){                     // BRGT  
          //printf("\nInstruction:BRGT\nComparing ACC and BUS...");
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
            if(!(FLAGS & 0x04) && !(FLAGS & 0x01)){
                PC = operand;
            }
            //printf("\nPC:"); 
           // printHex(PC, 16);

        } else if(inst_code == 0x11){                     // BRLT 
            //printf("\nInstruction:BRLT\nComparing ACC and BUS...");
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
            if(FLAGS & 0x04){
                PC = operand;
            }
            //printf("\nPC:"); 
            //printHex(PC, 16);

        } else if(inst_code == 0x1E){ 
           // printf("\nInstruction:ADD\n"); 
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
        } else if(inst_code == 0x1D){ 
           // printf("\nInstruction:SUB\n"); 
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
        } else if(inst_code == 0x1B){ 
           // printf("\nInstruction:MUL\n"); 
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
        } else if(inst_code == 0x1A){ 
           // printf("\nInstruction:AND\n"); 
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
        } else if(inst_code == 0x19){ 
           // printf("\nInstruction:OR\n");  
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
        } else if(inst_code == 0x18){ 
           // printf("\nInstruction:NOT\n"); 
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
        } else if(inst_code == 0x17){ 
           // printf("\nInstruction:XOR\n"); 
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
        } else if(inst_code == 0x16){ 
           // printf("\nInstruction:SHL\n"); 
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
        } else if(inst_code == 0x15){ 
           // printf("\nInstruction:SHR\n"); 
            CONTROL = inst_code; 
            BUS = MBR; 
            acc_val = ALU();
        } else if(inst_code == 0x1F){                     // EOP
           //printf("\nInstruction:EOP\nEnd of Program.\n");
            return 1;
        } else {
           //printf("\nUnknown instruction code:"); 
           // printHex(inst_code, BYTE_SIZE);
            return 0;
        }
        /*
        printf("\n\n=======================");
        printf("\nBus:");    
        printHex(BUS,   BYTE_SIZE);
        printf("\nAddress:");
        printHex(ADDR,  16);
        printf("\nPC:");     
        printHex(PC,    16);
        printf("\nMAR:");    
        printHex(MAR,   16);
        printf("\nIOAR:");   
        printHex(IO_AR, BYTE_SIZE);
        printf("\nIOBR:");   
        printHex(IO_BR, BYTE_SIZE);
        printf("\nACC:");    
        printHex(acc_val, BYTE_SIZE);
        printf("\nFLAGS:");  
        printHex(FLAGS, BYTE_SIZE);
        printf("\nControl:");
        printHex(CONTROL, BYTE_SIZE);

        printf("\nPress Enter for next instruction...");
        getchar();
        */
    }
}

// ─── TRACS Assembler ────────────────────────────────────────────────

typedef struct {
    char mnemonic[8];
    unsigned char opcode;   // 5-bit opcode (upper 5 bits of 16-bit word)
    int hasOperand;         // 1 if instruction takes an operand, 0 if not
} OpcodeEntry;

OpcodeEntry opcodeTable[] = {
    {"WM",   0x01, 1},
    {"RM",   0x02, 1},
    {"BR",   0x03, 1},
    {"RIO",  0x04, 1},
    {"WIO",  0x05, 1},
    {"WB",   0x06, 1},
    {"WIB",  0x07, 1},
    {"WACC", 0x09, 0},
    {"RACC", 0x0B, 0},
    {"SWAP", 0x0E, 0},
    {"BRE",  0x14, 1},
    {"BRNE", 0x13, 1},
    {"BRGT", 0x12, 1},
    {"BRLT", 0x11, 1},
    {"ADD",  0x1E, 0},
    {"SUB",  0x1D, 0},
    {"MUL",  0x1B, 0},
    {"AND",  0x1A, 0},
    {"OR",   0x19, 0},
    {"NOT",  0x18, 0},
    {"XOR",  0x17, 0},
    {"SHL",  0x16, 0},
    {"SHR",  0x15, 0},
    {"EOP",  0x1F, 0}
};

#define OPCODE_TABLE_SIZE (sizeof(opcodeTable) / sizeof(OpcodeEntry))

int lookupOpcode(const char *mnemonic, OpcodeEntry *out) {
    for (int i = 0; i < (int)OPCODE_TABLE_SIZE; i++) {
        if (strcmp(mnemonic, opcodeTable[i].mnemonic) == 0) {
            *out = opcodeTable[i];
            return 1;  // found
        }
    }
    return 0;  // not found
}

void assembleASM(const char *filename) {
    FILE *fin = fopen(filename, "r");
    if (!fin) {
        printf("Assembler Error: Cannot open file '%s'\n", filename);
        return;
    }

    // Build output filename: replace .asm extension with .txt
    char outFilename[256];
    strncpy(outFilename, filename, sizeof(outFilename) - 1);
    char *ext = strstr(outFilename, ".asm");
    if (ext) strncpy(ext, ".txt", 5);
    else strncat(outFilename, ".txt", sizeof(outFilename) - strlen(outFilename) - 1);

    FILE *fout = fopen(outFilename, "w");
    if (!fout) {
        printf("Assembler Error: Cannot create output file '%s'\n", outFilename);
        fclose(fin);
        return;
    }

    char line[128];
    int addr = 0;
    int lineNum = 0;
    int errors = 0;

    fprintf(fout, "// Auto-generated by TRACS Assembler\n");
    fprintf(fout, "// Source: %s\n\n", filename);

    while (fgets(line, sizeof(line), fin)) {
        lineNum++;

        // Strip inline comments (semicolon-style: ; comment)
        char *comment = strchr(line, ';');
        if (comment) *comment = '\0';

        // Trim leading whitespace
        char *p = line;
        while (*p == ' ' || *p == '\t') p++;

        // Skip blank lines
        if (*p == '\n' || *p == '\r' || *p == '\0') continue;

        // Parse tokens
		char tok1[32] = {0};
		char tok2[32] = {0};
		char tok3[32] = {0};

		int parsed = sscanf(p, "%31s %31s %31s", tok1, tok2, tok3);

		char mnemonic[8] = {0};
		char operandStr[32] = {0};

		int operand = 0;
		int hasOperandInLine = 0;

		// Detect label
		OpcodeEntry tempEntry;

		if (lookupOpcode(tok1, &tempEntry)) {
			// Normal instruction
			strcpy(mnemonic, tok1);

			if (parsed >= 2) {
				strcpy(operandStr, tok2);
				hasOperandInLine = 1;
			}

		} else {
			// First token is label
			if (parsed >= 2) {
				strcpy(mnemonic, tok2);

				if (parsed >= 3) {
					strcpy(operandStr, tok3);
					hasOperandInLine = 1;
				}
			} else {
				// Label-only line
				continue;
			}
		}

		// Parse operand
		if (hasOperandInLine) {
			char *endptr;
			operand = (int)strtol(operandStr, &endptr, 16);

			if (*endptr != '\0') {
				operand = 0;
			}
		}


		// Lookup opcode
		OpcodeEntry entry;
		if (!lookupOpcode(mnemonic, &entry)) {
			printf("Assembler Error [Line %d]: Unknown mnemonic '%s'\n", lineNum, mnemonic);
			errors++;
			continue;
		}

        // Warn if operand mismatch
        if (entry.hasOperand && !hasOperandInLine) {
            printf("Assembler Warning [Line %d]: '%s' expects an operand, defaulting to 0x000\n", lineNum, mnemonic);
        }
        if (!entry.hasOperand && hasOperandInLine) {
            printf("Assembler Warning [Line %d]: '%s' does not use an operand, ignoring 0x%X\n", lineNum, mnemonic, operand);
            operand = 0;
        }

        // Encode: 16-bit word = (opcode << 11) | (operand & 0x7FF)
        unsigned int word = ((unsigned int)(entry.opcode & 0x1F) << 11) | (operand & 0x7FF);
        unsigned char highByte = (word >> 8) & 0xFF;
        unsigned char lowByte  =  word       & 0xFF;

        // Write initMemory-style output
        fprintf(fout, "ADDR=0x%03X; BUS=0x%02X; MainMemory();   ", addr,     highByte);
        fprintf(fout, "ADDR=0x%03X; BUS=0x%02X; MainMemory();", addr + 1, lowByte);
        fprintf(fout, "   // %s", mnemonic);
        if (entry.hasOperand) fprintf(fout, " 0x%X", operand);
        fprintf(fout, "\n");

        addr += 2;
    }

    fclose(fin);
    fclose(fout);

    if (errors == 0)
        printf("Assembler: '%s' compiled successfully -> '%s' (%d instructions, %d bytes)\n",
               filename, outFilename, addr / 2, addr);
    else
        printf("Assembler: Completed with %d error(s). Check output.\n", errors);
}

int main(void){
    assembleASM("program.asm");
    initMemory();
    if(CU() == 1){
        printf("\nProgram run successfully!");
    }else{ 
        printf("\nError encountered, program terminated!");
    }
    return 0;
}