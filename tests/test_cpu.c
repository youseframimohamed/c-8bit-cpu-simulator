#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "cpu8.h"

static void test_cpu_reset(void)
{
    Cpu8 cpu;

    memset(&cpu, 0xFF, sizeof(cpu));
    cpu_reset(&cpu);

    assert(cpu.a == 0U);
    assert(cpu.b == 0U);
    assert(cpu.pc == 0U);
    assert(cpu.zero == false);
    assert(cpu.carry == false);
    assert(cpu.halted == false);
    assert(cpu.output_count == 0U);

    puts("PASS: CPU reset");
}

static void test_cpu_load(void)
{
    Cpu8 cpu;
    const uint8_t program[] = { OP_LDI, 10U, OP_HLT };

    cpu_reset(&cpu);

    assert(cpu_load(&cpu, 0U, program, sizeof(program)));
    assert(cpu.memory[0] == OP_LDI);
    assert(cpu.memory[1] == 10U);
    assert(cpu.memory[2] == OP_HLT);

    puts("PASS: CPU load");
}

static void test_cpu_load_boundary(void)
{
    Cpu8 cpu;
    const uint8_t value = 0xA5U;

    cpu_reset(&cpu);

    assert(cpu_load(&cpu, 255U, &value, 1U));
    assert(cpu.memory[255] == value);

    puts("PASS: CPU load boundary");
}

static void test_cpu_load_zero_length(void)
{
    Cpu8 cpu;
    const uint8_t data = 10U;

    cpu_reset(&cpu);
    cpu.memory[0] = 55U;

    assert(cpu_load(&cpu, 0U, &data, 0U));
    assert(cpu.memory[0] == 55U);

    puts("PASS: CPU load zero length");
}

static void test_cpu_load_invalid_arguments(void)
{
    Cpu8 cpu;
    const uint8_t data[] = { 1U, 2U };

    cpu_reset(&cpu);

    assert(!cpu_load(NULL, 0U, data, sizeof(data)));
    assert(!cpu_load(&cpu, 0U, NULL, sizeof(data)));

    puts("PASS: CPU load invalid arguments");
}

static void test_cpu_load_out_of_bounds(void)
{
    Cpu8 cpu;
    const uint8_t data[] = { 1U, 2U };

    cpu_reset(&cpu);

    assert(!cpu_load(&cpu, 255U, data, sizeof(data)));

    puts("PASS: CPU load out of bounds");
}

static void test_nop(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.memory[0] = OP_NOP;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.pc == 1U);

    puts("PASS: NOP");
}

static void test_ldi(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.memory[0] = OP_LDI;
    cpu.memory[1] = 42U;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.a == 42U);
    assert(cpu.zero == false);

    puts("PASS: LDI");
}

static void test_ldi_zero(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.memory[0] = OP_LDI;
    cpu.memory[1] = 0U;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.a == 0U);
    assert(cpu.zero == true);

    puts("PASS: LDI zero");
}

static void test_lda(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.memory[0] = OP_LDA;
    cpu.memory[1] = 100U;
    cpu.memory[100] = 25U;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.a == 25U);

    puts("PASS: LDA");
}

static void test_lda_zero(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.zero = false;
    cpu.memory[0] = OP_LDA;
    cpu.memory[1] = 100U;
    cpu.memory[100] = 0U;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.a == 0U);
    assert(cpu.zero == true);

    puts("PASS: LDA zero");
}

static void test_ldb(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.memory[0] = OP_LDB;
    cpu.memory[1] = 100U;
    cpu.memory[100] = 30U;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.b == 30U);

    puts("PASS: LDB");
}

static void test_ldb_zero(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.zero = false;
    cpu.memory[0] = OP_LDB;
    cpu.memory[1] = 100U;
    cpu.memory[100] = 0U;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.b == 0U);
    assert(cpu.zero == true);

    puts("PASS: LDB zero");
}

static void test_sta(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.a = 55U;
    cpu.memory[0] = OP_STA;
    cpu.memory[1] = 100U;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.memory[100] == 55U);

    puts("PASS: STA");
}

static void test_add_without_carry(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.a = 10U;
    cpu.b = 20U;
    cpu.memory[0] = OP_ADD;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.a == 30U);
    assert(cpu.carry == false);
    assert(cpu.zero == false);

    puts("PASS: ADD without carry");
}

static void test_add_with_carry(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.a = 250U;
    cpu.b = 10U;
    cpu.memory[0] = OP_ADD;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.a == 4U);
    assert(cpu.carry == true);
    assert(cpu.zero == false);

    puts("PASS: ADD with carry");
}

static void test_add_zero_result(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.a = 0U;
    cpu.b = 0U;
    cpu.memory[0] = OP_ADD;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.a == 0U);
    assert(cpu.zero == true);
    assert(cpu.carry == false);

    puts("PASS: ADD zero result");
}

static void test_sub_without_borrow(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.a = 30U;
    cpu.b = 10U;
    cpu.memory[0] = OP_SUB;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.a == 20U);
    assert(cpu.carry == false);

    puts("PASS: SUB without borrow");
}

static void test_sub_with_borrow(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.a = 5U;
    cpu.b = 10U;
    cpu.memory[0] = OP_SUB;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.a == 251U);
    assert(cpu.carry == true);

    puts("PASS: SUB with borrow");
}

static void test_sub_zero_result(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.a = 10U;
    cpu.b = 10U;
    cpu.memory[0] = OP_SUB;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.a == 0U);
    assert(cpu.zero == true);
    assert(cpu.carry == false);

    puts("PASS: SUB zero result");
}

static void test_jmp(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.memory[0] = OP_JMP;
    cpu.memory[1] = 100U;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.pc == 100U);

    puts("PASS: JMP");
}

static void test_jz_taken(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.zero = true;
    cpu.memory[0] = OP_JZ;
    cpu.memory[1] = 100U;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.pc == 100U);

    puts("PASS: JZ taken");
}

static void test_jz_not_taken(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.zero = false;
    cpu.memory[0] = OP_JZ;
    cpu.memory[1] = 100U;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.pc == 2U);

    puts("PASS: JZ not taken");
}

static void test_jc_taken(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.carry = true;
    cpu.memory[0] = OP_JC;
    cpu.memory[1] = 100U;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.pc == 100U);

    puts("PASS: JC taken");
}

static void test_jc_not_taken(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.carry = false;
    cpu.memory[0] = OP_JC;
    cpu.memory[1] = 100U;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.pc == 2U);

    puts("PASS: JC not taken");
}

static void test_out(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.a = 77U;
    cpu.memory[0] = OP_OUT;

    assert(cpu_step(&cpu) == CPU_OK);
    assert(cpu.output_count == 1U);
    assert(cpu.output[0] == 77U);

    puts("PASS: OUT");
}

static void test_out_buffer_full(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.output_count = CPU_OUT_MAX;
    cpu.memory[0] = OP_OUT;

    assert(cpu_step(&cpu) == CPU_ERROR_OUTPUT_FULL);
    assert(cpu.halted == true);

    puts("PASS: OUT buffer full");
}

static void test_hlt(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.memory[0] = OP_HLT;

    assert(cpu_step(&cpu) == CPU_HALTED);
    assert(cpu.halted == true);
    assert(cpu_step(&cpu) == CPU_HALTED);

    puts("PASS: HLT");
}

static void test_unknown_opcode(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.memory[0] = 0xFFU;

    assert(cpu_step(&cpu) == CPU_ERROR_UNKNOWN_OPCODE);
    assert(cpu.halted == true);

    puts("PASS: Unknown opcode");
}

static void test_invalid_arguments(void)
{
    assert(cpu_step(NULL) == CPU_ERROR_INVALID_ARGUMENT);
    assert(cpu_run(NULL, 10U) == CPU_ERROR_INVALID_ARGUMENT);

    puts("PASS: Invalid arguments");
}

static void test_cpu_run_halt(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.memory[0] = OP_NOP;
    cpu.memory[1] = OP_HLT;

    assert(cpu_run(&cpu, 10U) == CPU_HALTED);
    assert(cpu.pc == 2U);

    puts("PASS: CPU run until halt");
}

static void test_cpu_run_already_halted(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.halted = true;

    assert(cpu_run(&cpu, 10U) == CPU_HALTED);
    assert(cpu.pc == 0U);

    puts("PASS: CPU run already halted");
}

static void test_cpu_run_step_limit(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.memory[0] = OP_NOP;
    cpu.memory[1] = OP_NOP;

    assert(cpu_run(&cpu, 1U) == CPU_ERROR_STEP_LIMIT);
    assert(cpu.pc == 1U);

    puts("PASS: CPU run step limit");
}

static void test_cpu_run_zero_steps(void)
{
    Cpu8 cpu;

    cpu_reset(&cpu);
    cpu.memory[0] = OP_NOP;

    assert(cpu_run(&cpu, 0U) == CPU_ERROR_STEP_LIMIT);
    assert(cpu.pc == 0U);

    puts("PASS: CPU run zero steps");
}

int main(void)
{
    test_cpu_reset();
    test_cpu_load();
    test_cpu_load_boundary();
    test_cpu_load_zero_length();
    test_cpu_load_invalid_arguments();
    test_cpu_load_out_of_bounds();

    test_nop();
    test_ldi();
    test_ldi_zero();
    test_lda();
    test_lda_zero();
    test_ldb();
    test_ldb_zero();
    test_sta();

    test_add_without_carry();
    test_add_with_carry();
    test_add_zero_result();

    test_sub_without_borrow();
    test_sub_with_borrow();
    test_sub_zero_result();

    test_jmp();
    test_jz_taken();
    test_jz_not_taken();
    test_jc_taken();
    test_jc_not_taken();

    test_out();
    test_out_buffer_full();
    test_hlt();
    test_unknown_opcode();
    test_invalid_arguments();

    test_cpu_run_halt();
    test_cpu_run_already_halted();
    test_cpu_run_step_limit();
    test_cpu_run_zero_steps();

    puts("\nAll CPU tests passed.");

    return 0;
}