/**
 * @file   : gpio.h
 * @author : Shivani Sudhakar Naik
 * @date   : 27/02/2026
 * @brief  : GPIO module header for 1-bit implementation
 */

#ifndef GPIO_H
#define GPIO_H

#include <systemc>

class GpioModule : public sc_core::sc_module  // FIXED: sc_sore → sc_core
{
public:
    // Input ports
    sc_core::sc_in<sc_dt::sc_uint<32>>  p_dir;      // IODIR - Direction control
    sc_core::sc_in<sc_dt::sc_uint<32>>  p_set;      // IOSET - Set output
    sc_core::sc_in<sc_dt::sc_uint<32>>  p_clr;      // IOCLR - Clear output
    sc_core::sc_in<sc_dt::sc_uint<32>>  p_ext;      // External drive
    sc_core::sc_in<sc_dt::sc_uint<32>>  p_tmod;     // Test mode
    sc_core::sc_in<sc_dt::sc_uint<32>>  p_twrite;   // Test write value
    
    // Output port
    sc_core::sc_out<sc_dt::sc_uint<32>> p_pin;      // IOPIN - Actual pin state

    // Made public for tracing
    sc_dt::sc_uint<32> m_dir_reg;
    sc_dt::sc_uint<32> m_out_reg;

    SC_HAS_PROCESS(GpioModule);
    GpioModule(sc_core::sc_module_name name);

private:
    sc_dt::sc_uint<32> m_prev_pin;
    void gpio_update();
};

#endif