/**
 * @file   : main.cpp
 * @author : Shivani Sudhakar Naik
 * @date   : 27/02/2026
 * @brief  : Top level testbench for 1-bit GPIO with VCD trace
 */

#include <systemc>
#include "gpio.h"
#include "test.h"

int sc_main(int argc, char* argv[])
{
    using namespace sc_core;  // ADD this
    
    // Signals to connect modules
    sc_signal<sc_dt::sc_uint<32>> sig_dir;
    sc_signal<sc_dt::sc_uint<32>> sig_set;
    sc_signal<sc_dt::sc_uint<32>> sig_clr;
    sc_signal<sc_dt::sc_uint<32>> sig_ext;
    sc_signal<sc_dt::sc_uint<32>> sig_pin;
    sc_signal<sc_dt::sc_uint<32>> sig_tmod;
    sc_signal<sc_dt::sc_uint<32>> sig_twrite;

    // Create modules
    GpioModule gpio("gpio");
    driver test_driver("driver");

    // Connect GPIO module
    gpio.p_dir(sig_dir);
    gpio.p_set(sig_set);
    gpio.p_clr(sig_clr);
    gpio.p_ext(sig_ext);
    gpio.p_pin(sig_pin);
    gpio.p_tmod(sig_tmod);
    gpio.p_twrite(sig_twrite);

    // Connect Driver
    test_driver.p_dir(sig_dir);
    test_driver.p_set(sig_set);
    test_driver.p_clr(sig_clr);
    test_driver.p_ext(sig_ext);
    test_driver.p_tmod(sig_tmod);
    test_driver.p_twrite(sig_twrite);

    // Create trace file
    sc_trace_file *trace_file = sc_create_vcd_trace_file("gpio_waveform");
    trace_file->set_time_unit(1, SC_NS);
    
    // Trace all signals
    sc_trace(trace_file, sig_dir, "IODIR");
    sc_trace(trace_file, sig_set, "IOSET");
    sc_trace(trace_file, sig_clr, "IOCLR");
    sc_trace(trace_file, sig_ext, "EXT_DRIVE");
    sc_trace(trace_file, sig_pin, "IOPIN");
    sc_trace(trace_file, sig_tmod, "TEST_MODE");
    sc_trace(trace_file, sig_twrite, "TEST_WRITE");
    
    // Trace internal registers
    sc_trace(trace_file, gpio.m_dir_reg, "INTERNAL_DIR_REG");
    sc_trace(trace_file, gpio.m_out_reg, "INTERNAL_OUT_LATCH");


    // Run simulation
    sc_start(500, SC_NS);

    // Close trace file
    sc_close_vcd_trace_file(trace_file);


    return 0;
}