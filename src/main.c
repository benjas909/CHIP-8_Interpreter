#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define STACKSIZE 16
#define MEMSIZE 4096

uint8_t fontset[80] = {
  0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
  0x20, 0x60, 0x20, 0x20, 0x70, // 1
  0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
  0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
  0x90, 0x90, 0xF0, 0x10, 0x10, // 4
  0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
  0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
  0xF0, 0x10, 0x20, 0x40, 0x40, // 7
  0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
  0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
  0xF0, 0x90, 0xF0, 0x90, 0x90, // A
  0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
  0xF0, 0x80, 0x80, 0x80, 0xF0, // C
  0xE0, 0x90, 0x90, 0x90, 0xE0, // D
  0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
  0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

// Stack struct
typedef struct {
  uint16_t arr[STACKSIZE];
  uint16_t top;
} Stack;

// Stack functions

void initStack(Stack* stack) {
  stack->top = -1;
  memset(stack->arr, 0, sizeof(stack->arr));
}

bool isEmpty(Stack* stack) {
  return stack->top == -1;
}

bool isFull(Stack* stack) {
  return stack->top >= STACKSIZE - 1;
}

void push(Stack* stack, uint16_t value) {
  if (isFull(stack)) {
    printf("Stack Overflow.\n");
    return;
  }
  stack->arr[++stack->top] = value;
  printf("Pushed %d onto the stack.\n", value);
}

uint16_t pop(Stack* stack) {
  if (isEmpty(stack)) {
    printf("Nothing to pop, stack empty.\n");
    return -1;
  }

  uint16_t popped = stack->arr[stack->top];
  stack->top--;

  printf("Popped %d from the stack.\n", popped);
  return popped;
}

uint16_t peek(Stack* stack) {
  if (isEmpty(stack)) {
    printf("Nothing to see here big man, shit's empty.\n");
    return -1;
  }
  return stack->arr[stack->top];
}

// Chip struct
typedef struct {
  uint8_t RAM[MEMSIZE]; // 4 kb memory, size of char is 1 byte (8 bits)
  bool display[64 * 32]; // 64 x 32 screen
  uint16_t PC;
  uint16_t I;
  Stack stack;
  uint8_t delayTimer;
  uint8_t soundTimer;
  uint8_t V[16];

} Chip8;


/* Chip functions */
void loadFont(Chip8* CHIP) {
  for (uint16_t i = 0; i < sizeof(fontset); i++) {
    CHIP->RAM[0x50 + i] = fontset[i];
  }
}

uint16_t buildInst(uint8_t byte1, uint8_t byte2) {
  uint16_t pow = 10;
  while (byte2 >= pow) {
    pow *= 10;
  }
  return byte1 * pow + byte2;
}

void initChip(Chip8* CHIP) {
  CHIP->PC = 0x200; // Programs start at 0x200
  CHIP->I = 0;
  memset(CHIP->RAM, 0, sizeof(CHIP->RAM)); // Set memory to all 0s
  loadFont(CHIP);
  initStack(&CHIP->stack);
}


int main() {

  printf("Hello CHIP-8\n");
  return 0;
}
