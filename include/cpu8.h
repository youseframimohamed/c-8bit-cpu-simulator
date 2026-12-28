#ifndef CPU8_H
#define CPU8_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* CPU configuration */
#define CPU_MEM_SIZE 256U
#define CPU_OUT_MAX  16U

/* Instruction set */
typedef enum
{
    OP_NOP = 0x00,
    OP_LDA = 0x01,
    OP_LDB = 0x02,
    OP_ADD = 0x03,
    OP_SUB = 0x04,
    OP_STA = 0x05,
    OP_JMP = 0x06,
    OP_JZ  = 0x07,
    OP_JC  = 0x08,
    OP_OUT = 0x09,
    OP_HLT = 0x0A,
    OP_LDI = 0x0B

} Opcode;

/* CPU execution status */
typedef enum
{
    CPU_OK,
    CPU_HALTED,
    CPU_ERROR_INVALID_ARGUMENT,
    CPU_ERROR_UNKNOWN_OPCODE,
    CPU_ERROR_OUTPUT_FULL,
    CPU_ERROR_STEP_LIMIT

} CpuStatus;

/* CPU state */
typedef struct
{
    /* Main memory */
    uint8_t memory[CPU_MEM_SIZE];

    /* CPU registers */
    uint8_t a;
    uint8_t b;
    uint8_t pc;

    /* CPU flags */
    bool zero;
    bool carry;

    /* Execution state */
    bool halted;

    /* Output buffer */
    uint8_t output[CPU_OUT_MAX];
    size_t output_count;

} Cpu8;

/* CPU public API */
void cpu_reset(Cpu8 *cpu);

bool cpu_load(
    Cpu8 *cpu,
    uint8_t addr,
    const uint8_t *data,
    size_t length
);

CpuStatus cpu_step(Cpu8 *cpu);

CpuStatus cpu_run(Cpu8 *cpu, size_t max_steps);

#endif /* CPU8_H */