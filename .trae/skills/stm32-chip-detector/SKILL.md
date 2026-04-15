---
name: "stm32-chip-detector"
description: "Detects STM32 microcontroller chip model and specifications from project files. Invoke when user asks about chip model, wants to know the MCU, or before generating any code to identify target hardware."
---

# STM32 Chip Detector

Automatically detects STM32 chip model and specifications from project configuration files.

## Identification Process

### Step 1: Check Configuration Files (Priority Order)

1. **`.ioc` file** (STM32CubeMX configuration)
   - Path pattern: `*.ioc`
   - Key fields: `Mcu.Name`, `Mcu.UserName`, `Mcu.Family`

2. **`.mxproject` file**
   - Key field: `CDefines` contains `STM32Fxxx` definitions

3. **`.uvprojx` file** (Keil MDK project)
   - Contains `<Target>` and `<Device>` elements

4. **Header files**
   - `main.h` includes `stm32f*xx_hal.h`
   - `stm32f1xx.h` (or similar) in CMSIS device folder

5. **Startup files**
   - Pattern: `startup_stm32f103xb.s` → STM32F103xB series
   - Contains exact chip型号 in filename

### Step 2: Extract Chip Information

For each chip family, extract:

| Family | Key Identifiers | Typical Models |
|--------|-----------------|----------------|
| STM32F1 | `STM32F1xx`, `stm32f1xx_hal` | F103C8T6, F103RCT6, F103ZET6 |
| STM32F4 | `STM32F4xx`, `stm32f4xx_hal` | F407ZGT6, F429ZIT6, F401RET6 |
| STM32F7 | `STM32F7xx`, `stm32f7xx_hal` | F746NGT6, F769NIT6 |
| STM32H7 | `STM32H7xx`, `stm32h7xx_hal` | H743ZIT6, H743VIH6 |
| STM32L4 | `STM32L4xx`, `stm32l4xx_hal` | L476RGT6, L432KCU6 |

### Step 3: Decode Part Number

STM32 naming convention:
```
STM32[系列][管脚数][存储器类型][封装][温度范围]
```

Example: **STM32F103C8T6**
- F = 基本型 (Foundation)
- 103 = 主流型 (Mainstream)
- C = 48管脚
- 8 = 64KB Flash
- T = LQFP封装
- 6 = -40°C to 85°C

## Output Format

Always provide:
1. **Exact Part Number**: e.g., STM32F103C8T6
2. **Series**: e.g., STM32F1
3. **Core**: e.g., ARM Cortex-M3
4. **Clock Speed**: e.g., 72MHz
5. **Flash Size**: e.g., 64KB
6. **RAM Size**: e.g., 20KB
7. **Package**: e.g., LQFP-48
8. **Reference Files**: List which files confirmed the identification

## Trigger Conditions

**MUST invoke this skill when:**
- User asks "what chip is this project using"
- User asks about "MCU model" or "microcontroller"
- Before generating any code for STM32 projects
- User mentions creating a new STM32 feature/function
- User asks to port code to a different chip

## Code Comment Requirements

**MANDATORY: All generated code MUST include proper comments**

### Comment Standards

1. **File Header Comments** (every .c/.h file)
   ```c
   /**
     ******************************************************************************
     * @file    [filename].c
     * @author  [author]
     * @brief   [brief description of file purpose]
     ******************************************************************************
     * @attention
     *
     * [additional notes if needed]
     *
     ******************************************************************************
     */
   ```

2. **Function Comments**
   ```c
   /**
     * @brief  [function description]
     * @param  [param_name]: [param description]
     * @retval [return value description]
     */
   ```

3. **Section Comments** (for code blocks)
   ```c
   /* USER CODE BEGIN [section_name] */
   /* USER CODE END [section_name] */
   ```

4. **Inline Comments** (for complex logic)
   - Use Chinese comments (与用户语言一致)
   - Explain WHY, not WHAT
   - Keep comments concise and meaningful

### STM32-Specific Comments

Add chip-related context:
- Which peripheral is being used (e.g., UART1, DMA1, TIM2)
- Clock configuration (e.g., APB1 bus @ 36MHz)
- Pin assignments with alternate functions
- DMA channel/stream numbers

Example:
```c
/* DMA1 Channel 4 - USART1_TX (APB2 @ 72MHz) */
/* PA9  - USART1_TX (AF7 push-pull) */
/* PA10 - USART1_RX (AF7 floating input) */
```

### Critical Sections

**MUST comment:**
- Hardware initialization sequence
- Peripheral configuration
- Interrupt handlers
- DMA transfer configurations
- Clock settings

**Avoid:**
- Obvious comments (e.g., `i++; // i增加`)
- Outdated comments
- Commented-out code without explanation

## Quick Detection Commands

```bash
# Find .ioc files
glob pattern: **/*.ioc

# Find startup files (reveals exact chip)
glob pattern: **/startup_stm32*.s

# Search for chip definition in project files
grep pattern: STM32F[0-9][0-9][0-9][A-Z][0-9]
```

## Example Output

```
## STM32 Chip Detection Result

**Part Number**: STM32F103C8T6
**Series**: STM32F1 (Mainstream)
**Core**: ARM Cortex-M3
**Clock Speed**: 72MHz
**Flash**: 64KB
**RAM**: 20KB
**Package**: LQFP-48
**Voltage**: 2.0V - 3.6V

**Identification Sources**:
- test.ioc: Mcu.UserName=STM32F103C8Tx
- .mxproject: CDefines=STM32F103xB
- startup_stm32f103xb.s: Confirms xB (Medium Density) line
```
