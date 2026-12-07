#include "cpu.h"
#include "instructions.h"
#include "test.h"

TEST_SUITE(SEC, {
    TEST("SEC implied", {
        // Given:
        cpu.memory[0xFFFC] = SEC_IMPL;

        // When:
        cycles = executeInstruction(&cpu);

        // Then:
        EXPECT_EQ(cycles, 2     );
        EXPECT_EQ(cpu.pc, 0xFFFD);
        EXPECT_EQ(cpu.a , 0x00  );
        EXPECT_EQ(cpu.x , 0x00  );
        EXPECT_EQ(cpu.y , 0x00  );
        EXPECT_EQ(cpu.p , 0x01  );
        EXPECT_EQ(cpu.s , 0x00  );
    })
})
