#include "cpu.h"
#include "instructions.h"
#include "test.h"

TEST_SUITE(ADC, {
    TEST("ADC immediate", {
        // Given:
        PROGRAM(
           "LDA #9"
           "ADC #5"
        );

        // When:
        EXECUTE();

        // Then:
        EXPECT_EQ(cycles, 4     );
        EXPECT_EQ(cpu.pc, 0x8004);
        EXPECT_EQ(cpu.a , 0x0E  );
        EXPECT_EQ(cpu.x , 0x00  );
        EXPECT_EQ(cpu.y , 0x00  );
        // EXPECT_EQ(cpu.p , 0x02  );
        EXPECT_EQ(cpu.s , 0x00  );
    })
})
