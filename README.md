# CSCE 313: Embedded Systems

Quartus projects for an Intel FPGA board with a Nios II soft processor. The hardware is in Verilog and Platform Designer (`nios_system.qsys`). The software is C, written against the Nios II HAL.

- `Project1.c`, `Project2.c`: drive LED patterns, counters and seven-segment displays through memory-mapped PIO registers, with the mode read from a PIO input
- `test.v`: top-level Verilog module
- `nios_system/`: the generated Nios II system
- `software/`: Nios II applications and their board support packages (BSPs)
- `Project3/`: later project workspace

To rebuild, open `test.qpf` in Quartus and the `software/` projects in the Nios II Software Build Tools for Eclipse.
