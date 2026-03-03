/**
 * @file   : test.h
 * @author : Shivani Sudhakar Naik
 * @date   : 27/02/2026
 * @brief  : Test driver header for 1-bit GPIO
 */

#ifndef TEST_H
#define TEST_H

#include <systemc>

class driver : public sc_core::sc_module  // FIXED: sc_sore → sc_core
{
public:
    sc_core::sc_out<sc_dt::sc_uint<32>> p_dir;
    sc_core::sc_out<sc_dt::sc_uint<32>> p_set;
    sc_core::sc_out<sc_dt::sc_uint<32>> p_clr;
    sc_core::sc_out<sc_dt::sc_uint<32>> p_ext;
    sc_core::sc_out<sc_dt::sc_uint<32>> p_tmod;
    sc_core::sc_out<sc_dt::sc_uint<32>> p_twrite;

    SC_HAS_PROCESS(driver);
    driver(sc_core::sc_module_name name);

private:
    void gpio_update();
};

#endif