/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Rhythm & Shadows RPG
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <string.h>
#include <stdio.h>

/* UART and DMA handles */
UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_rx;
DMA_HandleTypeDef hdma_usart2_tx;

/* function prototypes */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_DMA_Init(void);

/* USER CODE BEGIN 0 */

/* global */
volatile uint8_t dataAvail = 0;
uint8_t rx_buff[1];

/* game variables */
uint8_t difficulty = 0;   /* 0 = easy and 1 = hard */
uint8_t danceStyle = 0;   /* 0 = ballet, 1 = hip=hop, and 2 = contemporary*/

/* player stats */
int rhythm = 0;
int energy = 0;
int creativity = 0;
int innerShadow = 0;
int reputation = 0;

/* ASCII art title */
uint8_t Title[] =
"\r\n"
"  ██████╗ ██╗  ██╗██╗   ██╗████████╗██╗  ██╗███╗   ███╗\r\n"
"  ██╔══██╗██║  ██║╚██╗ ██╔╝╚══██╔══╝██║  ██║████╗ ████║\r\n"
"  ██████╔╝███████║ ╚████╔╝    ██║   ███████║██╔████╔██║\r\n"
"  ██╔══██╗██╔══██║  ╚██╔╝     ██║   ██╔══██║██║╚██╔╝██║\r\n"
"  ██║  ██║██║  ██║   ██║      ██║   ██║  ██║██║ ╚═╝ ██║\r\n"
"  ╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝      ╚═╝   ╚═╝  ╚═╝╚═╝     ╚═╝\r\n"
"\r\n"
"      ░██████╗██╗  ██╗░█████╗░██████╗░░█████╗░░██╗░░░░░░░██╗░██████╗\r\n"
"      ██╔════╝██║  ██║██╔══██╗██╔══██╗██╔══██╗░██║░░██╗░░██║██╔════╝\r\n"
"      ╚█████╗░███████║███████║██║  ██║██║  ██║░╚██╗████╗██╔╝╚█████╗░\r\n"
"      ░╚═══██╗██╔══██║██╔══██║██║  ██║██║  ██║░░████╔═████║░░╚═══██╗\r\n"
"      ██████╔╝██║  ██║██║  ██║██████╔╝╚█████╔╝░░╚██╔╝░╚██╔╝░██████╔╝\r\n"
"      ╚═════╝ ╚═╝  ╚═╝╚═╝  ╚═╝╚═════╝  ╚════╝░░░ ╚═╝░░░╚═╝░░╚═════╝\r\n"
"\r\n"
"    ~ Explore the shadows. Dance your way to victory. ~\r\n"
"\r\n";

/* main menu */
uint8_t MainMenu[] =
"r\n"
"  ---------------------------\r\n"
"        MAIN MENU\r\n"
"  ---------------------------\r\n"
"  [P] Play\r\n"
"  [X] Exit\r\n"
"  ---------------------------\r\n"
"  > ";

/* character selection */
uint8_t CharSelect[] =
"\r\n"
"  ---------------------------\r\n"
"     CHARACTER SELECTION\r\n"
"  ---------------------------\r\n"
"  [1] Ballet\r\n"
"      Rhythm+3 Creativity+4\r\n"
"  [2] Hip-Hop\r\n"
"      Rhythm+4 Energy+4\r\n"
"  [3] Contemporary\r\n"
"      Balanced stats\r\n"
"  ---------------------------\r\n"
"  > ";

/* select difficulty level */
uint8_t DiffSelect[] =
"\r\n"
"  ---------------------------\r\n"
"     SELECT DIFFICULTY\r\n"
"  ---------------------------\r\n"
"  [E] Easy - Higher base stats\r\n"
"  [H] Hard - Lower base stats\r\n"
"  ---------------------------\r\n"
"  > ";

/* goodbye message */
uint8_t Goodbye[] =
"\r\n  Thanks for playing Rhythm & Shadows!\r\n"
"  Press the reset button to play again.\r\n";

/* USER CODE END 0 */

/* embedded assembly code*/
int asm_add(int a, int b)
{
    int result;
    __asm volatile (
        "ADD %0, %1, %2"
        : "=r" (result)
        : "r" (a), "r" (b)
    );
    return result;
}

/* UART */
void sendString(const char *s)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)s,
                      (uint16_t)strlen(s), 1000);
}

/* wait for character input */
char waitForInput(void)
{
    while (!dataAvail);
    dataAvail = 0;
    return (char)rx_buff[0];
}

/* show player stats */
void showStats(void)
{
    char buf[128];
    sendString("\r\n"
    			"  ---------------------------\r\n"
    			"         YOUR STATS\r\n"
    			"  ---------------------------\r\n");
    sprintf(buf, "  |  Rhythm:       %-13d|\r\n", rhythm);      sendString(buf);
    sprintf(buf, "  |  Energy:       %-13d|\r\n", energy);      sendString(buf);
    sprintf(buf, "  |  Creativity:   %-13d|\r\n", creativity);  sendString(buf);
    sprintf(buf, "  |  Inner Shadow: %-13d|\r\n", innerShadow); sendString(buf);
    sprintf(buf, "  |  Reputation:   %-13d|\r\n", reputation);  sendString(buf);
    sendString("   ---------------------------\r\n");
}

/* dancer ASCII art*/
void showDancer(void)
{
    sendString("\r\n");
    sendString("        o\r\n");
    sendString("       /|\\\r\n");
    sendString("       / \\\r\n");
    sendString("    ~ dancing ~\r\n");
    sendString("\r\n");
}

/* Shadowlight city ASCII art */
void showCity(void)
{
    sendString("\r\n");
    sendString("   |  |    |--|  |--|  \r\n");
    sendString("   |  |    |  |  |  |  \r\n");
    sendString("  _|__|____|__|__|__|___\r\n");
    sendString("  Shadowlight City\r\n");
    sendString("\r\n");
}

/* win screen ASCII art */
void showWinScreen(void)
{
    sendString("\r\n"
            "  ***************************\r\n"
            "   YOU ARE THE CHAMPION OF\r\n"
            "   SHADOWLIGHT CITY!\r\n"
            "     \\o/  You did it!  \\o/\r\n"
            "  ***************************\r\n"
               "\r\n");
}

/* lose screen ASCII art */
void showGameOver(void)
{
    sendString("\r\n"
    		 "  ***************************\r\n"
    		 "       G A M E  O V E R\r\n"
    		 "  You burned out before\r\n"
    		 "  your time...\r\n"
    		 "  Press reset to try again.\r\n"
    		 "  ***************************\r\n"
               "\r\n");
}

/* map */
void showMap(int currentRoom)
{
    sendString("\r\n"
               "  ╔══════════════════════════════════╗\r\n"
               "  ║      SHADOWLIGHT CITY MAP        ║\r\n"
               "  ╠══════════════════════════════════╣\r\n");
    sendString(currentRoom == 0 ? "  ║  [*] Shadow Alley                ║\r\n"
                                : "  ║  [ ] Shadow Alley                ║\r\n");
    sendString(currentRoom == 1 ? "  ║  [*] Underground Dance Hall      ║\r\n"
                                : "  ║  [ ] Underground Dance Hall      ║\r\n");
    sendString(currentRoom == 2 ? "  ║  [*] Shadow District             ║\r\n"
                                : "  ║  [ ] Shadow District             ║\r\n");
    sendString(currentRoom == 3 ? "  ║  [*] Spotlight Square            ║\r\n"
                                : "  ║  [ ] Spotlight Square            ║\r\n");
    sendString("  ╠══════════════════════════════════╣\r\n"
               "  ║   * = current location           ║\r\n"
               "  ╚══════════════════════════════════╝\r\n\r\n");
}

/* puzzle 1 in Shadow Alley*/
int puzzle1(void)
{
    char c;
    sendString("\r\n  LEX: 'Before you go further, prove you\r\n");
    sendString("  can keep a beat. Count the rhythm:\r\n");
    if (difficulty == 0) {
        sendString("  EASY: What comes next? 1, 2, 3, _?\r\n");
        sendString("  [4] or [5]?  > ");
        c = waitForInput();
        sendString("\r\n");
        return (c == '4');
    } else {
        sendString("  HARD: What comes next? 2, 4, 8, _?\r\n");
        sendString("  [14] press 1 / [16] press 2  > ");
        c = waitForInput();
        sendString("\r\n");
        return (c == '2');
    }
}

/* puzzle 2 in underground hall (battle) */
int puzzle2(void)
{
    char c;
    sendString("\r\n  ILLUME: 'You want to battle me? Answer\r\n");
    sendString("  this first - what defines Hip-Hop?\r\n");
    if (difficulty == 0) {
        sendString("  [1] The beat  [2] The silence  > ");
        c = waitForInput();
        sendString("\r\n");
        return (c == '1');
    } else {
        sendString("  HARD: Name the 4th element of Hip-Hop.\r\n");
        sendString("  [1] DJing  [2] MCing  [3] Graffiti  [4] B-boying  > ");
        c = waitForInput();
        sendString("\r\n");
        return (c == '4');
    }
}

/* puzzle 3 in shadow district */
int puzzle3(void)
{
    char c;
    sendString("\r\n  ELITE DANCER: 'The shadows test you.\r\n");
    sendString("  Which move requires the most control?\r\n");
    if (difficulty == 0) {
        sendString("  [1] A spin  [2] A freeze  > ");
        c = waitForInput();
        sendString("\r\n");
        return (c == '2');
    } else {
        sendString("  HARD: How many counts in a musical phrase?\r\n");
        sendString("  [1] 4  [2] 8  [3] 16  > ");
        c = waitForInput();
        sendString("\r\n");
        return (c == '2');
    }
}

/* main */
int main(void)
{
    char c;

    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_USART2_UART_Init();
    MX_DMA_Init();

    HAL_UART_Receive_IT(&huart2, rx_buff, 1);

    /* main menu */
    sendString((char *)Title);
    showCity();
    sendString((char *)MainMenu);

    while (1)
    {
        c = waitForInput();

        if (c == 'x' || c == 'X') {
            sendString((char *)Goodbye);
            while(1);
        }

        if (c != 'p' && c != 'P') {
            sendString("\r\n  Invalid input. Press P to play or X to exit.\r\n  > ");
            continue;
        }

        /* character selection */
        sendString((char *)CharSelect);

        c = waitForInput();
        if      (c == '1') { danceStyle = 0; sendString("\r\n  Ballet selected!\r\n"); }
        else if (c == '2') { danceStyle = 1; sendString("\r\n  Hip-Hop selected!\r\n"); }
        else               { danceStyle = 2; sendString("\r\n  Contemporary selected!\r\n"); }

        /* select difficulty */
        sendString((char *)DiffSelect);

        c = waitForInput();
        if (c == 'e' || c == 'E') {
            difficulty = 0;
            sendString("\r\n  Easy mode selected!\r\n");
        } else {
            difficulty = 1;
            sendString("\r\n  Hard mode selected!\r\n");
        }

        /* initialize stats with embedded assembly */
        int base = (difficulty == 0) ? 5 : 3;
        if (danceStyle == 0) {        /* ballet */
            rhythm      = asm_add(base, 0);
            energy      = asm_add(base, -1);
            creativity  = asm_add(base, 2);
            innerShadow = asm_add(base, -2);
            reputation  = asm_add(base, 0);
        } else if (danceStyle == 1) { /* hip-hop */
            rhythm      = asm_add(base, 2);
            energy      = asm_add(base, 2);
            creativity  = asm_add(base, 0);
            innerShadow = asm_add(base, 0);
            reputation  = asm_add(base, 0);
        } else {                      /* contemporary */
            rhythm      = asm_add(base, 1);
            energy      = asm_add(base, 1);
            creativity  = asm_add(base, 1);
            innerShadow = asm_add(base, 0);
            reputation  = asm_add(base, 0);
        }

        showStats();
        sendString("  Press any key to enter Shadowlight City...\r\n");
        waitForInput();

        /* display text for scene in Shadow Alley */
        showMap(0);
        sendString("  === SHADOW ALLEY ===\r\n");
        sendString("  Graffiti covers the walls. A speaker\r\n");
        sendString("  crackles in the corner. Lex leans\r\n");
        sendString("  against the wall watching you.\r\n\r\n");
        showDancer();
        sendString("  LEX: 'So you want to rise in this city?\r\n");
        sendString("  You'll need to prove yourself first.'\r\n\r\n");
        sendString("  [T] Talk to Lex\r\n");
        sendString("  [P] Practice routine\r\n");
        sendString("  [M] Show map\r\n");
        sendString("  > ");

        c = waitForInput();
        if (c == 't' || c == 'T') {
            sendString("\r\n  LEX: 'The Underground Hall is where\r\n");
            sendString("  the real dancers battle. Beat Illume\r\n");
            sendString("  and the city will notice you.'\r\n");
            rhythm = asm_add(rhythm, 1);
            sendString("  [Rhythm +1]\r\n");
        } else if (c == 'm' || c == 'M') {
            showMap(0);
        } else {
            sendString("\r\n  You practice your routine...\r\n");
            rhythm = asm_add(rhythm, 1);
            energy = asm_add(energy, -1);
            sendString("  [Rhythm +1, Energy -1]\r\n");
        }

        /* puzzle 1 */
        int p1 = puzzle1();
        if (p1) {
            sendString("  Correct! Lex nods in approval.\r\n");
            rhythm = asm_add(rhythm, 1);
            sendString("  [Rhythm +1]\r\n");
        } else {
            sendString("  Wrong answer. You stumble.\r\n");
            energy = asm_add(energy, -1);
            sendString("  [Energy -1]\r\n");
        }

        if (energy <= 0) { showGameOver(); while(1); }

        sendString("\r\n  Press any key to move to the\r\n");
        sendString("  Underground Dance Hall...\r\n");
        waitForInput();

        /* display text for scene in Underground Dance Hall */
        showMap(1);
        sendString("  === UNDERGROUND DANCE HALL ===\r\n");
        sendString("  The stage pulses with energy.\r\n");
        sendString("  Illume stands center stage,\r\n");
        sendString("  arms crossed, eyes locked on you.\r\n\r\n");
        sendString("  [B] Battle Illume\r\n");
        sendString("  [M] Show map\r\n");
        sendString("  > ");

        c = waitForInput();
        if (c == 'm' || c == 'M') { showMap(1); }

        /* puzzle 2 */
        int p2 = puzzle2();
        if (p2) {
            sendString("  Illume looks surprised. The crowd cheers!\r\n");
            reputation = asm_add(reputation, 1);
            sendString("  [Reputation +1]\r\n");
        } else {
            sendString("  Illume laughs. You feel drained.\r\n");
            energy = asm_add(energy, -2);
            sendString("  [Energy -2]\r\n");
        }

        if (energy <= 0) { showGameOver(); while(1); }

        /* dance battle vs Illume */
        sendString("\r\n  You step onto the stage...\r\n");
        showDancer();
        int battleScore = asm_add(rhythm, energy);
        battleScore     = asm_add(battleScore, creativity);

        if (battleScore >= (difficulty == 0 ? 12 : 15)) {
            sendString("  YOU WIN the battle! Illume bows.\r\n");
            reputation = asm_add(reputation, 1);
            sendString("  [Reputation +1]\r\n");
        } else {
            sendString("  Illume outperforms you. Keep training.\r\n");
            energy = asm_add(energy, -1);
            sendString("  [Energy -1]\r\n");
        }

        if (energy <= 0) { showGameOver(); while(1); }

        sendString("\r\n  Press any key to move to\r\n");
        sendString("  the Shadow District...\r\n");
        waitForInput();

        /* text display for scene in Shadow District */
        showMap(2);
        sendString("  === SHADOW DISTRICT ===\r\n");
        sendString("  Neon lights flood the dance floor.\r\n");
        sendString("  The Elite Shadow Dancer watches\r\n");
        sendString("  from the shadows.\r\n\r\n");
        sendString("  [C] Challenge the Elite\r\n");
        sendString("  [P] Practice more\r\n");
        sendString("  [M] Show map\r\n");
        sendString("  > ");

        c = waitForInput();
        if (c == 'p' || c == 'P') {
            sendString("\r\n  You practice on the neon floor...\r\n");
            rhythm = asm_add(rhythm, 1);
            energy = asm_add(energy, -1);
            sendString("  [Rhythm +1, Energy -1]\r\n");
        } else if (c == 'm' || c == 'M') {
            showMap(2);
        }

        /* puzzle 3 */
        int p3 = puzzle3();
        if (p3) {
            sendString("  The Elite nods. 'You know your craft.'\r\n");
            creativity = asm_add(creativity, 1);
            sendString("  [Creativity +1]\r\n");
        } else {
            sendString("  The Elite shakes their head.\r\n");
            innerShadow = asm_add(innerShadow, 1);
            sendString("  [Inner Shadow +1]\r\n");
        }

        if (energy <= 0) { showGameOver(); while(1); }

        sendString("\r\n  Press any key to reach\r\n");
        sendString("  Spotlight Square - the final stage!\r\n");
        waitForInput();

        /* text display for scene 4 in Spotlight Square */
        showMap(3);
        sendString("  === SPOTLIGHT SQUARE ===\r\n");
        sendString("  The entire city is watching.\r\n");
        sendString("  This is your final performance.\r\n\r\n");
        showDancer();
        showStats();

        /* final outcome */
        if (energy <= 3) {
            showGameOver();
        } else if (rhythm >= 8 && innerShadow <= 4) {
            sendString("  CHAMPION OF SHADOWLIGHT CITY!\r\n");
            showWinScreen();
        } else {
            sendString("  SHADOW DANCE LEGEND!\r\n");
            showWinScreen();
        }

        while(1); /* game ended */
    }
}

/* clock */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
        Error_Handler();

    RCC_OscInitStruct.OscillatorType      = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState            = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState        = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource       = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM            = 1;
    RCC_OscInitStruct.PLL.PLLN            = 10;
    RCC_OscInitStruct.PLL.PLLP            = RCC_PLLP_DIV7;
    RCC_OscInitStruct.PLL.PLLQ            = RCC_PLLQ_DIV2;
    RCC_OscInitStruct.PLL.PLLR            = RCC_PLLR_DIV2;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
        Error_Handler();

    RCC_ClkInitStruct.ClockType      = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                     | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
        Error_Handler();
}

/* USART2 Init */
static void MX_USART2_UART_Init(void)
{
    huart2.Instance                    = USART2;
    huart2.Init.BaudRate               = 115200;
    huart2.Init.WordLength             = UART_WORDLENGTH_8B;
    huart2.Init.StopBits               = UART_STOPBITS_1;
    huart2.Init.Parity                 = UART_PARITY_NONE;
    huart2.Init.Mode                   = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl              = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling           = UART_OVERSAMPLING_16;
    huart2.Init.OneBitSampling         = UART_ONE_BIT_SAMPLE_DISABLE;
    huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
    if (HAL_UART_Init(&huart2) != HAL_OK)
        Error_Handler();
}

/* DMA Init */
static void MX_DMA_Init(void)
{
    __HAL_RCC_DMA1_CLK_ENABLE();
    HAL_NVIC_SetPriority(DMA1_Channel6_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel6_IRQn);
    HAL_NVIC_SetPriority(DMA1_Channel7_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel7_IRQn);
}

/* GPIO Init */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOH_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin  = B1_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

    GPIO_InitStruct.Pin   = LD2_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);
}

/* UART RX Callback */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    HAL_UART_Receive_IT(&huart2, rx_buff, 1);
    dataAvail = 1;
}

/* Error Handler */
void Error_Handler(void)
{
    __disable_irq();
    while (1) {}
}
