#include "cpu.h"
#include "instructions.h"
#include "test.h"

TEST_SUITE(TSX, {
    TEST("TSX implied", {
        // Given:
        cpu.s              = 0xFE;
        cpu.memory[0x01FF] = 0xBE;
        cpu.memory[0xFFFC] = TSX_IMPL;

        // When:
        cycles = executeInstruction(&cpu);

        // Then:
        EXPECT_EQ(cycles, 2     );
        EXPECT_EQ(cpu.pc, 0xFFFD);
        EXPECT_EQ(cpu.a , 0x00  );
        EXPECT_EQ(cpu.x , 0xBE  );
        EXPECT_EQ(cpu.y , 0x00  );
        EXPECT_EQ(cpu.p , 0x80  );
        EXPECT_EQ(cpu.s , 0xFF  );
    })
})
