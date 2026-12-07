#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "../include/instructions.h"
#include "test.h"

#define ERROR(a) \
    fprintf(stderr, "Error: %s\n", a); \
    exit(EXIT_FAILURE)

typedef uint8_t u8;
typedef uint16_t u16;

enum Mnemonic {
    ADC,
    AND,
    ASL,
    BCC,
    BCS,
    BEQ,
    BIT,
    BMI,
    BNE,
    BPL,
    BRK,
    BVC,
    BVS,
    CLC,
    CLD,
    CLI,
    CLV,
    CMP,
    CPX,
    CPY,
    DEC,
    DEX,
    DEY,
    EOR,
    INC,
    INX,
    INY,
    JMP,
    JSR,
    LDA,
    LDX,
    LDY,
    LSR,
    NOP,
    ORA,
    PHA,
    PHP,
    PLA,
    PLP,
    ROL,
    ROR,
    RTI,
    RTS,
    SBC,
    SEC,
    SED,
    SEI,
    STA,
    STX,
    STY,
    TAX,
    TAY,
    TSX,
    TXA,
    TXS,
    TYA,
};

enum AddressingMode {
    ABS,
    ABSX,
    ABSY,
    IMM,
    IMPL,
    IND,
    INDX,
    INDY,
    ZPG,
    ZPGX,
    ZPGY,
};

int parse_mnemonic(char* line, int* i) {
    while (isspace(line[*i])) (*i)++;

    if (!isalpha(line[*i])) {
        ERROR("Unrecognized token.");
    }

    if ((*i) + 3 > strlen(line)) {
        ERROR("Unrecognized mnemonic.");
    }

    #define MNEMONIC(a, b) if (strncmp(line + (*i), a, 3) == 0) { (*i) += 3; return b; }

    MNEMONIC("ADC", ADC)
    MNEMONIC("AND", AND)
    MNEMONIC("ASL", ASL)
    MNEMONIC("BCC", BCC)
    MNEMONIC("BCS", BCS)
    MNEMONIC("BEQ", BEQ)
    MNEMONIC("BIT", BIT)
    MNEMONIC("BMI", BMI)
    MNEMONIC("BNE", BNE)
    MNEMONIC("BPL", BPL)
    MNEMONIC("BRK", BRK)
    MNEMONIC("BVC", BVC)
    MNEMONIC("BVS", BVS)
    MNEMONIC("CLC", CLC)
    MNEMONIC("CLD", CLD)
    MNEMONIC("CLI", CLI)
    MNEMONIC("CLV", CLV)
    MNEMONIC("CMP", CMP)
    MNEMONIC("CPX", CPX)
    MNEMONIC("CPY", CPY)
    MNEMONIC("DEC", DEC)
    MNEMONIC("DEX", DEX)
    MNEMONIC("DEY", DEY)
    MNEMONIC("EOR", EOR)
    MNEMONIC("INC", INC)
    MNEMONIC("INX", INX)
    MNEMONIC("INY", INY)
    MNEMONIC("JMP", JMP)
    MNEMONIC("JSR", JSR)
    MNEMONIC("LDA", LDA)
    MNEMONIC("LDX", LDX)
    MNEMONIC("LDY", LDY)
    MNEMONIC("LSR", LSR)
    MNEMONIC("NOP", NOP)
    MNEMONIC("ORA", ORA)
    MNEMONIC("PHA", PHA)
    MNEMONIC("PHP", PHP)
    MNEMONIC("PLA", PLA)
    MNEMONIC("PLP", PLP)
    MNEMONIC("ROL", ROL)
    MNEMONIC("ROR", ROR)
    MNEMONIC("RTI", RTI)
    MNEMONIC("RTS", RTS)
    MNEMONIC("SBC", SBC)
    MNEMONIC("SEC", SEC)
    MNEMONIC("SED", SED)
    MNEMONIC("SEI", SEI)
    MNEMONIC("STA", STA)
    MNEMONIC("STX", STX)
    MNEMONIC("STY", STY)
    MNEMONIC("TAX", TAX)
    MNEMONIC("TAY", TAY)
    MNEMONIC("TSX", TSX)
    MNEMONIC("TXA", TXA)
    MNEMONIC("TXS", TXS)
    MNEMONIC("TYA", TYA)

    ERROR("Unrecognized mnemonic.");
}

int peek_addressing_mode(char* line, int* i) {
    while (isspace(line[*i])) (*i)++;

    if (line[*i] == '\0') {
        return IMPL;
    }

    if (line[*i] == '#') {
        (*i)++;

        return IMM;
    }

    if (line[*i] == '(') {
        (*i)++;
    }

    return -1;
}

int parse_operand(char* line, int* i) {
    while (isspace(line[*i])) (*i)++;

    char operand[256];
    int j = *i;

    if (line[*i] == '$') {
        (*i)++;

        if (!isxdigit(line[j])) {
            ERROR("Invalid token. Hexadecimal digit expected.");
        }

        while (isxdigit(line[j])) j++;
    } else {
        if (!isdigit(line[j])) {
            ERROR("Invalid token. Decimal digit expected.");
        }

        while (isdigit(line[j])) j++;
    }

    strncpy(operand, line + (*i), j - (*i));
    *i = j;

    return atoi(operand);
}

int parse_addressing_mode(char* line, int* i, int arg_count) {
    while (isspace(line[*i])) (*i)++;

    if (line[*i] == '\0') {
        return arg_count == 1 ? ZPG : ABS;
    } else if (line[*i] == ')') {
        (*i)++;
        
        if (line[*i] == '\0') {
            return IND;
        }

        if (line[*i] == ',') {
            (*i)++;

            if (line[*i] == 'Y') {
                (*i)++;
                
                return INDY;
            }

            ERROR("Invalid syntax.");
        }

        ERROR("Invalid syntax.");
    } else if (line[*i] == ',') {
        (*i)++;

        if (line[*i] == 'X') {
            (*i)++;

            if (line[*i] == ')') {
                (*i)++;

                return INDX;
            } else if (line[*i] == '\0') {
                return arg_count == 1 ? ZPGX : ABSX;
            }

            ERROR("Invalid syntax.");
        } else if (line[*i] == 'Y') {
            (*i)++;

            if (line[*i] == '\0') {
                return arg_count == 1 ? ZPGY : ABSY;
            }

            ERROR("Invalid syntax.");
        }

        ERROR("Invalid syntax.");
    }

    ERROR("Invalid syntax.");
}

u8 parse_instruction(int mnemonic, int mode) {
    #define SWITCH(a) case a: switch (mode) {
    #define CASE(a, b) case a: return b; break;
    #define DEFAULT() default: ERROR("Invalid addressing mode."); break; }
    
    switch (mnemonic) {
        SWITCH(ADC)
            CASE(IMM , ADC_IMM )
            CASE(ZPG , ADC_ZPG )
            CASE(ZPGX, ADC_ZPGX)
            CASE(ABS , ADC_ABS )
            CASE(ABSX, ADC_ABSX)
            CASE(ABSY, ADC_ABSY)
            CASE(INDX, ADC_INDX)
            CASE(INDY, ADC_INDY)
            DEFAULT()
        SWITCH(AND)
            CASE(IMM , AND_IMM )
            CASE(ZPG , AND_ZPG )
            CASE(ZPGX, AND_ZPGX)
            CASE(ABS , AND_ABS )
            CASE(ABSX, AND_ABSX)
            CASE(ABSY, AND_ABSY)
            CASE(INDX, AND_INDX)
            CASE(INDY, AND_INDY)
            DEFAULT()
        SWITCH(ASL)
            CASE(IMPL, ASL_ACC )
            CASE(ZPG , ASL_ZPG )
            CASE(ZPGX, ASL_ZPGX)
            CASE(ABS , ASL_ABS )
            CASE(ABSX, ASL_ABSX)
            DEFAULT()
        SWITCH(BCC)
            CASE(ZPG , BCC_REL )
            DEFAULT()
        SWITCH(BCS)
            CASE(ZPG , BCS_REL )
            DEFAULT()
        SWITCH(BEQ)
            CASE(ZPG , BEQ_REL )
            DEFAULT()
        SWITCH(BIT)
            CASE(ZPG , BIT_ZPG )
            CASE(ABS , BIT_ABS )
            DEFAULT()
        SWITCH(BMI)
            CASE(ZPG , BMI_REL )
            DEFAULT()
        SWITCH(BNE)
            CASE(ZPG , BNE_REL )
            DEFAULT()
        SWITCH(BPL)
            CASE(ZPG , BPL_REL )
            DEFAULT()
        SWITCH(BRK)
            CASE(IMPL, BRK_IMPL)
            DEFAULT()
        SWITCH(BVC)
            CASE(ZPG , BVC_REL )
            DEFAULT()
        SWITCH(BVS)
            CASE(ZPG , BVS_REL )
            DEFAULT()
        SWITCH(CLC)
            CASE(IMPL, CLC_IMPL)
            DEFAULT()
        SWITCH(CLD)
            CASE(IMPL, CLD_IMPL)
            DEFAULT()
        SWITCH(CLI)
            CASE(IMPL, CLI_IMPL)
            DEFAULT()
        SWITCH(CLV)
            CASE(IMPL, CLV_IMPL)
            DEFAULT()
        SWITCH(CMP)
            CASE(IMM , CMP_IMM )
            CASE(ZPG , CMP_ZPG )
            CASE(ZPGX, CMP_ZPGX)
            CASE(ABS , CMP_ABS )
            CASE(ABSX, CMP_ABSX)
            CASE(ABSY, CMP_ABSY)
            CASE(INDX, CMP_INDX)
            CASE(INDY, CMP_INDY)
            DEFAULT()
        SWITCH(CPX)
            CASE(IMM , CPX_IMM )
            CASE(ZPG , CPX_ZPG )
            CASE(ABS , CPX_ABS )
            DEFAULT()
        SWITCH(CPY)
            CASE(IMM , CPY_IMM )
            CASE(ZPG , CPY_ZPG )
            CASE(ABS , CPY_ABS )
            DEFAULT()
        SWITCH(DEC)
            CASE(ZPG , DEC_ZPG )
            CASE(ZPGX, DEC_ZPGX)
            CASE(ABS , DEC_ABS )
            CASE(ABSX, DEC_ABSX)
            DEFAULT()
        SWITCH(DEX)
            CASE(IMPL, DEX_IMPL)
            DEFAULT()
        SWITCH(DEY)
            CASE(IMPL, DEY_IMPL)
            DEFAULT()
        SWITCH(EOR)
            CASE(IMM , EOR_IMM )
            CASE(ZPG , EOR_ZPG )
            CASE(ZPGX, EOR_ZPGX)
            CASE(ABS , EOR_ABS )
            CASE(ABSX, EOR_ABSX)
            CASE(ABSY, EOR_ABSY)
            CASE(INDX, EOR_INDX)
            CASE(INDY, EOR_INDY)
            DEFAULT()
        SWITCH(INC)
            CASE(ZPG , INC_ZPG )
            CASE(ZPGX, INC_ZPGX)
            CASE(ABS , INC_ABS )
            CASE(ABSX, INC_ABSX)
            DEFAULT()
        SWITCH(INX)
            CASE(IMPL, INX_IMPL)
            DEFAULT()
        SWITCH(INY)
            CASE(IMPL, INY_IMPL)
            DEFAULT()
        SWITCH(JMP)
            CASE(ABS , JMP_ABS )
            CASE(IND , JMP_IND )
            DEFAULT()
        SWITCH(JSR)
            CASE(ABS , JSR_ABS )
            DEFAULT()
        SWITCH(LDA)
            CASE(IMM , LDA_IMM )
            CASE(ZPG , LDA_ZPG )
            CASE(ZPGX, LDA_ZPGX)
            CASE(ABS , LDA_ABS )
            CASE(ABSX, LDA_ABSX)
            CASE(ABSY, LDA_ABSY)
            CASE(INDX, LDA_INDX)
            CASE(INDY, LDA_INDY)
            DEFAULT()
        SWITCH(LDX)
            CASE(IMM , LDX_IMM )
            CASE(ZPG , LDX_ZPG )
            CASE(ZPGY, LDX_ZPGY)
            CASE(ABS , LDX_ABS )
            CASE(ABSY, LDX_ABSY)
            DEFAULT()
        SWITCH(LDY)
            CASE(IMM , LDY_IMM )
            CASE(ZPG , LDY_ZPG )
            CASE(ZPGX, LDY_ZPGX)
            CASE(ABS , LDY_ABS )
            CASE(ABSX, LDY_ABSX)
            DEFAULT()
        SWITCH(LSR)
            CASE(IMPL, LSR_ACC )
            CASE(ZPG , LSR_ZPG )
            CASE(ZPGX, LSR_ZPGX)
            CASE(ABS , LSR_ABS )
            CASE(ABSX, LSR_ABSX)
            DEFAULT()
        SWITCH(NOP)
            CASE(IMPL, NOP_IMPL)
            DEFAULT()
        SWITCH(ORA)
            CASE(IMM , ORA_IMM )
            CASE(ZPG , ORA_ZPG )
            CASE(ZPGX, ORA_ZPGX)
            CASE(ABS , ORA_ABS )
            CASE(ABSX, ORA_ABSX)
            CASE(ABSY, ORA_ABSY)
            CASE(INDX, ORA_INDX)
            CASE(INDY, ORA_INDY)
            DEFAULT()
        SWITCH(PHA)
            CASE(IMPL, PHA_IMPL)
            DEFAULT()
        SWITCH(PHP)
            CASE(IMPL, PHP_IMPL)
            DEFAULT()
        SWITCH(PLA)
            CASE(IMPL, PLA_IMPL)
            DEFAULT()
        SWITCH(PLP)
            CASE(IMPL, PLP_IMPL)
            DEFAULT()
        SWITCH(ROL)
            CASE(IMPL, ROL_ACC )
            CASE(ZPG , ROL_ZPG )
            CASE(ZPGX, ROL_ZPGX)
            CASE(ABS , ROL_ABS )
            CASE(ABSX, ROL_ABSX)
            DEFAULT()
        SWITCH(ROR)
            CASE(IMPL, ROR_ACC )
            CASE(ZPG , ROR_ZPG )
            CASE(ZPGX, ROR_ZPGX)
            CASE(ABS , ROR_ABS )
            CASE(ABSX, ROR_ABSX)
            DEFAULT()
        SWITCH(RTI)
            CASE(IMPL, RTI_IMPL)
            DEFAULT()
        SWITCH(RTS)
            CASE(IMPL, RTS_IMPL)
            DEFAULT()
        SWITCH(SBC)
            CASE(IMM , SBC_IMM )
            CASE(ZPG , SBC_ZPG )
            CASE(ZPGX, SBC_ZPGX)
            CASE(ABS , SBC_ABS )
            CASE(ABSX, SBC_ABSX)
            CASE(ABSY, SBC_ABSY)
            CASE(INDX, SBC_INDX)
            CASE(INDY, SBC_INDY)
            DEFAULT()
        SWITCH(SEC)
            CASE(IMPL, SEC_IMPL)
            DEFAULT()
        SWITCH(SED)
            CASE(IMPL, SED_IMPL)
            DEFAULT()
        SWITCH(SEI)
            CASE(IMPL, SEI_IMPL)
            DEFAULT()
        SWITCH(STA)
            CASE(ZPG , STA_ZPG )
            CASE(ZPGX, STA_ZPGX)
            CASE(ABS , STA_ABS )
            CASE(ABSX, STA_ABSX)
            CASE(ABSY, STA_ABSY)
            CASE(INDX, STA_INDX)
            CASE(INDY, STA_INDY)
            DEFAULT()
        SWITCH(STX)
            CASE(ZPG , STX_ZPG )
            CASE(ZPGY, STX_ZPGY)
            CASE(ABS , STX_ABS )
            DEFAULT()
        SWITCH(STY)
            CASE(ZPG , STY_ZPG )
            CASE(ZPGX, STY_ZPGX)
            CASE(ABS , STY_ABS )
            DEFAULT()
        SWITCH(TAX)
            CASE(IMPL, TAX_IMPL)
            DEFAULT()
        SWITCH(TAY)
            CASE(IMPL, TAY_IMPL)
            DEFAULT()
        SWITCH(TSX)
            CASE(IMPL, TSX_IMPL)
            DEFAULT()
        SWITCH(TXA)
            CASE(IMPL, TXA_IMPL)
            DEFAULT()
        SWITCH(TXS)
            CASE(IMPL, TXS_IMPL)
            DEFAULT()
        SWITCH(TYA)
            CASE(IMPL, TYA_IMPL)
            DEFAULT()
    }
}

void parse_program(char* text, u8* mem) {
    char lines[256][256];
    int line_count = 0;
    int text_i = 0;
    int text_j = 1;

    while (text_j < strlen(text) - 1) {
        if (text[text_j + 2] == '\0') {
            strncpy(lines[line_count], text + text_i, text_j - text_i + 2);
            line_count++;
            break;
        } else if (isupper(text[text_j]) && isupper(text[text_j + 1]) && isupper(text[text_j + 2])) {
            strncpy(lines[line_count], text + text_i, text_j - text_i);
            text_i = text_j;
            line_count++;
        }

        text_j++;
    }

    int mem_i = 0;
    
    for (int line = 0; line < line_count; line++) {
        int i = 0;
        int mnemonic = parse_mnemonic(lines[line], &i);
        int mode = peek_addressing_mode(lines[line], &i);
        int operand;
        int arg_count = 0;

        if (mode != IMPL) {
            operand = parse_operand(lines[line], &i);

            if (operand > 255) {
                arg_count = 2;
            } else {
                arg_count = 1;
            }
        }

        if (mode == -1) {
            mode = parse_addressing_mode(lines[line], &i, arg_count);
        }

        u8 instruction = parse_instruction(mnemonic, mode);
        u8 args[2];
        args[0] = ((u16)operand) & 0xFF;
        args[1] = ((u16)operand >> 8) & 0xFF;

        if (arg_count == 0) {
            mem[mem_i] = instruction;
            mem_i++;
        } else if (arg_count == 1) {
            mem[mem_i] = instruction;
            mem[mem_i + 1] = args[0];
            mem_i += 2;
        } else if (arg_count == 2) {
            mem[mem_i] = instruction;
            mem[mem_i + 1] = args[0];
            mem[mem_i + 2] = args[1];
            mem_i += 3;
        }
    }
}
