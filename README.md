# MIPS ISA Simulator — ECE586 Team 10

A C implementation of a MIPS instruction set simulator, built as the final project for ECE586. The simulator performs:

1. **Functional simulation** — executes a MIPS memory image and reports the architectural results.
2. **Timing simulation (no forwarding)** — models a pipelined datapath without hazard forwarding.
3. **Timing simulation (with forwarding)** — models the same pipeline with forwarding enabled.
4. **Speedup analysis** — compares cycle counts between the two timing models.

## Repository Structure

```
ECE586_Team10_Project_Deliverables/
├── docs/
│   ├── Project_Report.pdf            # Full project write-up
│   └── Roles_and_Responsibilities.pdf
└── source/
    ├── bin/
    │   └── mips_sim.exe              # Prebuilt Windows binary
    ├── include/
    │   ├── mips_decode.h
    │   ├── mips_func_sim.h
    │   ├── mips_output.h
    │   ├── mips_timing_sim.h
    │   └── mips_types.h
    ├── input/
    │   ├── ece586 sample_memory_image.txt
    │   └── input.txt
    ├── src/
    │   ├── main.c
    │   ├── mips_decode.c
    │   ├── mips_func_sim.c
    │   ├── mips_output.c
    │   └── mips_timing_sim.c
    └── build_and_run.bat             # Windows build/run script
```

## Building & Running

### Windows
Run the provided batch script, which compiles the source and runs the simulator:
```
source\build_and_run.bat
```

### Manual build (gcc, any platform)
```bash
gcc -Isource/include -o mips_sim source/src/*.c
./mips_sim source/input/input.txt
```

The program accepts an optional memory image file as its first argument; it defaults to `input.txt` if none is provided.

## Output

The simulator prints, in order:
- Functional simulation results
- Timing simulation results (no forwarding)
- Timing simulation results (with forwarding)
- A speedup comparison between the two timing models

## Documentation

See `docs/Project_Report.pdf` for the full design write-up and `docs/Roles_and_Responsibilities.pdf` for team contributions.

## Team

ECE586 Team 10
