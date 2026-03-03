/**
 * @file   : test.cpp
 * @author : Shivani Sudhakar Naik
 * @date   : 27/02/2026
 * @brief  : Test driver for 1-bit GPIO with all 13 test cases
 */
#include "test.h"
#include <iostream>

driver::driver(sc_core::sc_module_name name):sc_core::sc_module(name)  // FIXED: sc_core::
{
    SC_THREAD(gpio_update);
}

void driver::gpio_update()
{
    using namespace sc_core;  // ADD this for SC_NS
    
    std::cout<<"\n"<<"Driver Starting GPIO Test Sequence"<<std::endl;
    p_dir.write(0);
    p_set.write(0);
    p_clr.write(0);
    p_ext.write(0);
    p_tmod.write(0);
    p_twrite.write(0);
    wait(10, SC_NS);

    /// TEST T1: Reset state
    std::cout << "\n TEST T1: Reset state" << std::endl;
    std::cout << "   Inputs: IODIR=0, IOSET=0, IOCLR=0, EXT=0" << std::endl;
    std::cout << "   Expect: IOPIN=0" << std::endl;
    wait(10, SC_NS);

    /// TEST T2: Input reads external HIGH
    std::cout << "\n TEST T2: Input reads external HIGH" << std::endl;
    std::cout << "   Inputs: IODIR=0, EXT=1" << std::endl;
    std::cout << "   Expect: IOPIN=1" << std::endl;
    p_ext.write(1);
    wait(10, SC_NS);

    /// TEST T3: Input reads external LOW
    std::cout << "\n TEST T3: Input reads external LOW" << std::endl;
    std::cout << "   Inputs: IODIR=0, EXT=0" << std::endl;
    std::cout << "   Expect: IOPIN=0" << std::endl;
    p_ext.write(0);
    wait(10, SC_NS);

    /// TEST T4: Configure as output
    std::cout << "\n TEST T4: Configure as output" << std::endl;
    std::cout << "   Inputs: IODIR=1" << std::endl;
    std::cout << "   Expect: Direction changes (output mode)" << std::endl;
    p_dir.write(1);
    wait(10, SC_NS);

    /// TEST T5: SET output pin
    std::cout << "\n TEST T5: SET output pin" << std::endl;
    std::cout << "   Inputs: IODIR=1, IOSET=1" << std::endl;
    std::cout << "   Expect: IOPIN=1" << std::endl;
    p_set.write(1);
    wait(10, SC_NS);
    p_set.write(0);
    wait(10, SC_NS);

    /// TEST T6: CLEAR output pin
    std::cout << "\n TEST T6: CLEAR output pin" << std::endl;
    std::cout << "   Inputs: IODIR=1, IOCLR=1" << std::endl;
    std::cout << "   Expect: IOPIN=0" << std::endl;
    p_clr.write(1);
    wait(10, SC_NS);
    p_clr.write(0);
    wait(10, SC_NS);

    /// TEST T7: Write 0 to SET (no effect)
    std::cout << "\n TEST T7: Write 0 to SET (no effect)" << std::endl;
    std::cout << "   First set pin HIGH" << std::endl;
    p_set.write(1);
    wait(10, SC_NS);
    p_set.write(0);
    wait(10, SC_NS);
    std::cout << "   Now write IOSET=0 (should do nothing)" << std::endl;
    p_set.write(0);
    wait(10, SC_NS);

    /// TEST T8: Write 0 to CLEAR (no effect)
    std::cout << "\n TEST T8: Write 0 to CLEAR (no effect)" << std::endl;
    std::cout << "   First clear pin LOW" << std::endl;
    p_clr.write(1);
    wait(10, SC_NS);
    p_clr.write(0);
    wait(10, SC_NS);
    std::cout << "   Now write IOCLR=0 (should do nothing)" << std::endl;
    p_clr.write(0);
    wait(10, SC_NS);

    /// TEST T9: SET on INPUT pin (ignored)
    std::cout << "\n TEST T9: SET on INPUT pin (ignored)" << std::endl;
    std::cout << "   Switch to input mode" << std::endl;
    p_dir.write(0);
    wait(10, SC_NS);
    std::cout << "   Set external HIGH" << std::endl;
    p_ext.write(1);
    wait(10, SC_NS);
    std::cout << "   Try to SET (should be ignored)" << std::endl;
    p_set.write(1);
    wait(10, SC_NS);
    p_set.write(0);
    wait(10, SC_NS);

    /// TEST T10: CLEAR on INPUT pin (ignored)
    std::cout << "\n TEST T10: CLEAR on INPUT pin (ignored)" << std::endl;
    std::cout << "   Try to CLEAR (should be ignored)" << std::endl;
    p_clr.write(1);
    wait(10, SC_NS);
    p_clr.write(0);
    wait(10, SC_NS);

    /// TEST T11: Race - SET then CLEAR (CLEAR wins)
    std::cout << "\n TEST T11: Race - SET then CLEAR (CLEAR wins)" << std::endl;
    std::cout << "   Switch back to output mode" << std::endl;
    p_dir.write(1);
    wait(10, SC_NS);
    std::cout << "   In same delta: SET=1, CLEAR=1" << std::endl;
    std::cout << "   Expect: CLEAR wins → IOPIN=0" << std::endl;
    p_set.write(1);
    p_clr.write(1);
    wait(10, SC_NS);
    p_set.write(0);
    p_clr.write(0);
    wait(10, SC_NS);

    /// TEST T12: Race - CLEAR then SET (SET wins)
    std::cout << "\n TEST T12: Race - CLEAR then SET (SET wins)" << std::endl;
    std::cout << "   In same delta: CLEAR=1, SET=1" << std::endl;
    std::cout << "   Expect: SET wins → IOPIN=1" << std::endl;
    p_clr.write(1);
    p_set.write(1);
    wait(10, SC_NS);
    p_set.write(0);
    p_clr.write(0);
    wait(10, SC_NS);

    /// TEST T13: Test mode direct write
    std::cout << "\n"<<" TEST T13: Test mode direct write" << std::endl;
    std::cout << "   Enable test mode and write 1 directly" << std::endl;
    std::cout << "   Expect: IOPIN=1 (bypasses normal logic)" << std::endl;
    p_tmod.write(1);
    p_twrite.write(1);
    wait(10, SC_NS);
    std::cout << "   Disable test mode" << std::endl;
    p_tmod.write(0);
    p_twrite.write(0);
    wait(10, SC_NS);
}