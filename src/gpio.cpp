/**
 * @file   : test.cpp
 * @author : Shivani Sudhakar Naik
 * @date   : 27/02/2026
 * @brief  : Testing bits 14 and 15 of GPIO
 */

#include "test.h"
#include <iostream>
#include <iomanip>

int pass_count = 0;
int test_count = 0;

void check_result(std::string test_name, int expected, int actual, int mask)
{
    test_count++;
    if((actual & mask) == (expected & mask)) {
        std::cout << "  ✓ " << test_name << " passed" << std::endl;
        pass_count++;
    } else {
        std::cout << "  ✗ " << test_name << " failed" << std::endl;
        std::cout << "    Expected: 0x" << std::hex << (expected & mask) << std::dec << std::endl;
        std::cout << "    Got: 0x" << std::hex << (actual & mask) << std::dec << std::endl;
    }
}

driver::driver(sc_core::sc_module_name name) : sc_module(name)
{
    SC_THREAD(gpio_update);
}

void driver::gpio_update()
{
    // Bit masks for bits 14 and 15
    int BIT14 = 0x00004000;  // bit 14
    int BIT15 = 0x00008000;  // bit 15
    int BOTH = BIT14 | BIT15;
    
    int value;

    std::cout << "\n==========================================" << std::endl;
    std::cout << "Testing GPIO bits 14 and 15" << std::endl;
    std::cout << "==========================================" << std::endl;

    // Initialize everything to 0
    p_dir.write(0);
    p_set.write(0);
    p_clr.write(0);
    p_ext.write(0);
    p_tmod.write(0);
    p_twrite.write(0);
    wait(10, SC_NS);

    // Test 1: Set bits 14 and 15 as output
    std::cout << "\nTest 1: Set bits 14 and 15 as output" << std::endl;
    p_dir.write(BOTH);
    wait(10, SC_NS);

    // Test 2: Set bit 14 only
    std::cout << "\nTest 2: Set bit 14 only" << std::endl;
    p_set.write(BIT14);
    wait(10, SC_NS);
    value = p_pin.read();
    check_result("Bit 14 set", BIT14, value, BIT14);
    p_set.write(0);
    wait(10, SC_NS);

    // Test 3: Set bit 15 only
    std::cout << "\nTest 3: Set bit 15 only" << std::endl;
    p_set.write(BIT15);
    wait(10, SC_NS);
    value = p_pin.read();
    check_result("Bit 15 set", BIT15, value, BIT15);
    p_set.write(0);
    wait(10, SC_NS);

    // Test 4: Set both bits
    std::cout << "\nTest 4: Set both bits" << std::endl;
    p_set.write(BOTH);
    wait(10, SC_NS);
    value = p_pin.read();
    check_result("Both bits set", BOTH, value, BOTH);
    p_set.write(0);
    wait(10, SC_NS);

    // Test 5: Clear bit 14 only
    std::cout << "\nTest 5: Clear bit 14 only" << std::endl;
    p_set.write(BOTH);  // First set both
    wait(10, SC_NS);
    p_set.write(0);
    wait(10, SC_NS);
    
    p_clr.write(BIT14);  // Then clear bit 14
    wait(10, SC_NS);
    value = p_pin.read();
    check_result("Bit 14 cleared, bit 15 stays", BIT15, value, BOTH);
    p_clr.write(0);
    wait(10, SC_NS);

    // Test 6: Clear bit 15 only
    std::cout << "\nTest 6: Clear bit 15 only" << std::endl;
    p_set.write(BOTH);  // First set both
    wait(10, SC_NS);
    p_set.write(0);
    wait(10, SC_NS);
    
    p_clr.write(BIT15);  // Then clear bit 15
    wait(10, SC_NS);
    value = p_pin.read();
    check_result("Bit 15 cleared, bit 14 stays", BIT14, value, BOTH);
    p_clr.write(0);
    wait(10, SC_NS);

    // Test 7: Clear both bits
    std::cout << "\nTest 7: Clear both bits" << std::endl;
    p_set.write(BOTH);  // First set both
    wait(10, SC_NS);
    p_set.write(0);
    wait(10, SC_NS);
    
    p_clr.write(BOTH);  // Then clear both
    wait(10, SC_NS);
    value = p_pin.read();
    check_result("Both bits cleared", 0, value, BOTH);
    p_clr.write(0);
    wait(10, SC_NS);

    // Test 8: Mix with external inputs
    std::cout << "\nTest 8: Mix with external inputs" << std::endl;
    p_dir.write(BOTH);  // Only bits 14/15 as output
    p_ext.write(0x0F0F0F0F);  // External pattern on other pins
    wait(10, SC_NS);
    
    p_set.write(BOTH);  // Set our bits
    wait(10, SC_NS);
    value = p_pin.read();
    
    int expected = BOTH | (0x0F0F0F0F & ~BOTH);
    check_result("Bits 14/15 set, others follow external", expected, value, 0xFFFFFFFF);
    p_set.write(0);
    wait(10, SC_NS);

    // Test 9: Race condition on bit 14
    std::cout << "\nTest 9: Race condition on bit 14 (SET then CLEAR)" << std::endl;
    p_dir.write(BIT14);
    wait(10, SC_NS);
    
    p_set.write(BIT14);
    p_clr.write(BIT14);  // CLEAR after SET
    wait(10, SC_NS);
    value = p_pin.read();
    check_result("SET then CLEAR - CLEAR wins", 0, value, BIT14);
    p_set.write(0);
    p_clr.write(0);
    wait(10, SC_NS);

    // Test 10: Different operations on bits 14 and 15
    std::cout << "\nTest 10: Set bit 14, clear bit 15 same cycle" << std::endl;
    p_dir.write(BOTH);
    wait(10, SC_NS);
    
    p_set.write(BOTH);  // Set both first
    wait(10, SC_NS);
    p_set.write(0);
    wait(10, SC_NS);
    
    p_set.write(BIT14);
    p_clr.write(BIT15);
    wait(10, SC_NS);
    value = p_pin.read();
    check_result("Bit 14 set, bit 15 cleared", BIT14, value, BOTH);
    p_set.write(0);
    p_clr.write(0);
    wait(10, SC_NS);

    // Test 11: Test mode
    std::cout << "\nTest 11: Test mode on bits 14 and 15" << std::endl;
    p_tmod.write(BOTH);
    p_twrite.write(BOTH);
    wait(10, SC_NS);
    value = p_pin.read();
    check_result("Test mode forces bits high", BOTH, value, BOTH);
    p_tmod.write(0);
    p_twrite.write(0);
    wait(10, SC_NS);

    // Summary
    std::cout << "\n==========================================" << std::endl;
    std::cout << "Summary: " << pass_count << "/" << test_count << " tests passed" << std::endl;
    if(pass_count == test_count) {
        std::cout << "All tests passed for bits 14 and 15!" << std::endl;
    }
    std::cout << "==========================================" << std::endl;
}