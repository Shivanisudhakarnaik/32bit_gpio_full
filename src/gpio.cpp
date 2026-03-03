/**
 * @file   : gpio.cpp
 * @author : Shivani Sudhakar Naik
 * @date   : 27/02/2026
 * @brief  : Implementation of 32-Bit GPIO
 */

#include "gpio.h"
#include <iostream>
#include <iomanip>

GpioModule::GpioModule(sc_core::sc_module_name name)
    : sc_core::sc_module(name)
    , m_dir_reg(0)
    , m_out_reg(0)
    , m_prev_pin(0)
{
    SC_METHOD(gpio_update);
    sensitive << p_dir << p_set << p_clr << p_ext << p_tmod << p_twrite;
    p_pin.initialize(0);
}

void GpioModule::gpio_update()
{
    // Read all 32-bit inputs
    sc_dt::sc_uint<32> dir = p_dir.read();
    sc_dt::sc_uint<32> set = p_set.read();
    sc_dt::sc_uint<32> clr = p_clr.read();
    sc_dt::sc_uint<32> ext = p_ext.read();
    sc_dt::sc_uint<32> tmod = p_tmod.read();
    sc_dt::sc_uint<32> twrite = p_twrite.read();

    // Debug print
    std::cout << "🔄 GPIO Update at " << sc_core::sc_time_stamp() << std::endl;
    std::cout << "   IODIR=0x" << std::hex << dir 
              << ", IOSET=0x" << set 
              << ", IOCLR=0x" << clr
              << ", EXT=0x" << ext << std::dec << std::endl;

    // Update direction register
    m_dir_reg = dir;

    // Handle test mode
    if(tmod != 0)
    {
        m_out_reg = twrite;
        std::cout << "   🔬 TEST MODE: direct write 0x" << std::hex << twrite << std::dec << std::endl;
    }
    else
    {
        // SET operation: m_out_reg |= (set & dir)
        sc_dt::sc_uint<32> set_mask = set & m_dir_reg;
        if(set_mask != 0)
        {
            m_out_reg = m_out_reg | set_mask;
            std::cout << "   📝 SET mask: 0x" << std::hex << set_mask << std::dec << std::endl;
        }
        
        // CLEAR operation: m_out_reg &= ~(clr & dir)
        sc_dt::sc_uint<32> clr_mask = clr & m_dir_reg;
        if(clr_mask != 0)
        {
            m_out_reg = m_out_reg & ~clr_mask;
            std::cout << "   📝 CLEAR mask: 0x" << std::hex << clr_mask << std::dec << std::endl;
        }
    }

    // Calculate actual pin state
    sc_dt::sc_uint<32> actual_pin = (m_out_reg & m_dir_reg) | (ext & ~m_dir_reg);

    std::cout << "   Actual pin state: 0x" << std::hex << actual_pin << std::dec << std::endl;
    std::cout << "   Internal: DIR=0x" << std::hex << m_dir_reg 
              << ", OUT=0x" << m_out_reg << std::dec << std::endl;

    // Write to output
    p_pin.write(actual_pin);

    // Check if changed
    if(actual_pin != m_prev_pin)
    {
        std::cout << "   PIN CHANGED from 0x" << std::hex << m_prev_pin 
                  << " to 0x" << actual_pin << std::dec << std::endl;
        m_prev_pin = actual_pin;
    }
    
    std::cout << "----------------------------------------" << std::endl;
}