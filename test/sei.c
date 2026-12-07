#include "cpu.h"
#include "instructions.h"
#include "test.h"

TEST_SUITE(SEI, {
    TEST("SEI implied", {
        // Given:
        cpu.memory[0xFFFC] = SEI_IMPL;

        // When:
        cycles = executeInstruction(&cpu);

        // Then:
        EXPECT_EQ(cycles, 2     );
        EXPECT_EQ(cpu.pc, 0xFFFD);
        EXPECT_EQ(cpu.a , 0x00  );
        EXPECT_EQ(cpu.x , 0x00  );
        EXPECT_EQ(cpu.y , 0x00  );
        EXPECT_EQ(cpu.p , 0x04  );
        EXPECT_EQ(cpu.s , 0x00  );
    })
})
