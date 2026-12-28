#include "cpu8.h"

#include <string.h>

/* Fetch the next byte from memory and advance PC. */
static uint8_t fetch(Cpu8 *cpu)
{
    uint8_t value = cpu->memory[cpu->pc];
    cpu->pc++;

    return value;
}

/* Reset the CPU to its initial state. */
void cpu_reset(Cpu8 *cpu)
{
    if (cpu != NULL)
    {
        memset(cpu, 0, sizeof(*cpu));
    }
}

/* Load a program into CPU memory. */
bool cpu_load(
    Cpu8 *cpu,
    uint8_t addr,
    const uint8_t *data,
    size_t length
)
{
    if (cpu == NULL || data == NULL)
    {
        return false;
    }

    if (length > CPU_MEM_SIZE - (size_t)addr)
    {
        return false;
    }

    memcpy(&cpu->memory[addr], data, length);

    return true;
}

/* Execute one CPU instruction. */
CpuStatus cpu_step(Cpu8 *cpu)
{
    uint8_t opcode;
    uint8_t operand;

    if (cpu == NULL)
    {
        return CPU_ERROR_INVALID_ARGUMENT;
    }

    if (cpu->halted)
    {
        return CPU_HALTED;
    }

    opcode = fetch(cpu);

    switch (opcode)
    {
        case OP_NOP:
            break;

        case OP_LDA:
            operand = fetch(cpu);
            cpu->a = cpu->memory[operand];
            cpu->zero = (cpu->a == 0U);
            break;

        case OP_LDB:
            operand = fetch(cpu);
            cpu->b = cpu->memory[operand];
            cpu->zero = (cpu->b == 0U);
            break;

        case OP_LDI:
            cpu->a = fetch(cpu);
            cpu->zero = (cpu->a == 0U);
            break;

        case OP_ADD:
        {
            uint16_t result = (uint16_t)cpu->a + (uint16_t)cpu->b;

            cpu->carry = (result > UINT8_MAX);
            cpu->a = (uint8_t)result;
            cpu->zero = (cpu->a == 0U);
            break;
        }

        case OP_SUB:
        {
            cpu->carry = (cpu->a < cpu->b);
            cpu->a = (uint8_t)(cpu->a - cpu->b);
            cpu->zero = (cpu->a == 0U);
            break;
        }

        case OP_STA:
            operand = fetch(cpu);
            cpu->memory[operand] = cpu->a;
            break;

        case OP_JMP:
            operand = fetch(cpu);
            cpu->pc = operand;
            break;

        case OP_JZ:
            operand = fetch(cpu);

            if (cpu->zero)
            {
                cpu->pc = operand;
            }
            break;

        case OP_JC:
            operand = fetch(cpu);

            if (cpu->carry)
            {
                cpu->pc = operand;
            }
            break;

        case OP_OUT:
            if (cpu->output_count >= CPU_OUT_MAX)
            {
                cpu->halted = true;
                return CPU_ERROR_OUTPUT_FULL;
            }

            cpu->output[cpu->output_count] = cpu->a;
            cpu->output_count++;
            break;

        case OP_HLT:
            cpu->halted = true;
            return CPU_HALTED;

        default:
            cpu->halted = true;
            return CPU_ERROR_UNKNOWN_OPCODE;
    }

    return CPU_OK;
}

/* Run the CPU until it halts or reaches the step limit. */
CpuStatus cpu_run(Cpu8 *cpu, size_t max_steps)
{
    size_t steps;

    if (cpu == NULL)
    {
        return CPU_ERROR_INVALID_ARGUMENT;
    }

    if (cpu->halted)
    {
        return CPU_HALTED;
    }

    for (steps = 0U; steps < max_steps; steps++)
    {
        CpuStatus status = cpu_step(cpu);

        if (status != CPU_OK)
        {
            return status;
        }
    }

    return CPU_ERROR_STEP_LIMIT;
}