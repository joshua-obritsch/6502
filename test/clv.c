#include "cpu.h"
#include "instructions.h"
#include "test.h"

TEST_SUITE(CLV, {
    TEST("CLV implied", {
        // Given:
        cpu.v              = 1;
        cpu.memory[0xFFFC] = CLV_IMPL;

        // When:
        cycles = executeInstruction(&cpu);

        // Then:
        EXPECT_EQ(cycles, 2     );
        EXPECT_EQ(cpu.pc, 0xFFFD);
        EXPECT_EQ(cpu.a , 0x00  );
        EXPECT_EQ(cpu.x , 0x00  );
        EXPECT_EQ(cpu.y , 0x00  );
        EXPECT_EQ(cpu.p , 0x00  );
        EXPECT_EQ(cpu.s , 0x00  );
    })
})
