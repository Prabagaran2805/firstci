/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "display.h"
#include "main.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim1;  // 100hz  gor pulse 1 to 4
TIM_HandleTypeDef htim3;  // pwm gen channel 1  for  1mhz
TIM_HandleTypeDef htim14; // 16 khz internsity  for variation
TIM_HandleTypeDef htim16; // treatment_time

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void        SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM14_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM16_Init(void);
void        buzzer_toggle(uint16_t value);
void        buzzer_off(void);
void        buzzer_off(void);
void        select_intensity(uint8_t duty_cycle);
void        buzzer_off(void);
void        buzzer(uint16_t value);
/* USER CODE BEGIN PFP */
void Glcd_DisplayCharspcial1(unsigned char* ptr_array, uint8_t page, uint8_t col, uint8_t chip)
{

    int i;

    for (i = 0; i < 13; i++)
    {
        // write top half (page)
        GLCD_SetCursor(chip, page, col + i);
        glcd_data_write(ptr_array[i]);
        // write bottom half (page+1)
        GLCD_SetCursor(chip, page + 1, col + i);
        glcd_data_write(ptr_array[i + 13]);
        HAL_Delay(10);
    }
}
//this array contains the array of spotcure  character
unsigned char special[8][26]     = {{0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x7E, 0xE7, 0xC3, 0xC3, 0x03, 0x0F, 0x0E,
                                     0x30, 0x78, 0xF0, 0xE0, 0xC0, 0xC0, 0xC0, 0xE0, 0x63, 0x3F, 0x1F, 0x00, 0x00}, // s
                                    {0x00, 0x30, 0x30, 0xB0, 0xF8, 0xFE, 0x3E, 0x30, 0x10, 0x00, 0x00, 0x00, 0x00,
                                     0x00, 0x00, 0x38, 0x7F, 0x7F, 0x33, 0x18, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00}, // t
                                    {0x00, 0x00, 0x80, 0xC0, 0xE0, 0x30, 0x18, 0x08, 0x1C, 0x1C, 0x18, 0x00, 0x00,
                                     0x00, 0x1E, 0x1F, 0x3F, 0x70, 0x70, 0x60, 0x70, 0x38, 0x18, 0x00, 0x00, 0x00}, // c
                                    {0x00, 0x00, 0x00, 0x00, 0xC0, 0xE0, 0x60, 0x30, 0x70, 0xF0, 0xE0, 0xC0, 0x00,
                                     0x00, 0x00, 0x3C, 0x7F, 0xFF, 0xE0, 0xC0, 0x60, 0x70, 0x3F, 0x1F, 0x07, 0x00}, // o
                                    {0x00, 0x80, 0xC0, 0x60, 0x30, 0xB0, 0xF0, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00,
                                     0x3E, 0x3F, 0x73, 0x70, 0x71, 0x31, 0x19, 0x1D, 0x0C, 0x00, 0x00, 0x00, 0x00}, // e
                                    {0x00, 0x00, 0x00, 0x80, 0xC0, 0x60, 0xE0, 0xF0, 0xC0, 0xE0, 0x70, 0x30, 0x10,
                                     0x00, 0x00, 0x00, 0x00, 0x70, 0x7E, 0x3F, 0x07, 0x01, 0x00, 0x00, 0x00, 0x00}, // r
                                    {0x00, 0x40, 0x20, 0xF0, 0xF0, 0xF0, 0x00, 0x00, 0xC0, 0xF0, 0xF0, 0x10, 0x00,
                                     0x00, 0x00, 0x3E, 0x3F, 0x37, 0x18, 0x0C, 0x3E, 0x7F, 0x27, 0x10, 0x08, 0x00}, // u
                                    {0x00, 0x00, 0x80, 0xC0, 0x60, 0xF0, 0xF0, 0x80, 0xC0, 0x60, 0xF0, 0xF0, 0xE0,
                                     0x00, 0x00, 0x00, 0xF0, 0xFF, 0x7F, 0xC3, 0xC1, 0x60, 0x38, 0x1F, 0x0F, 0x03}};
unsigned char Untitled16x8[][30] = {
    // hms boder line
    {0x00, 0xF8, 0xFC, 0xFE, 0x1E, 0x06, 0x06, 0x06, 0x86, 0x46, 0x3E, 0xFE, 0xFC, 0xF8, 0x00,
     0x00, 0x1F, 0x3F, 0x7F, 0x78, 0x64, 0x62, 0x61, 0x60, 0x60, 0x78, 0x7F, 0x3F, 0x1F, 0x00}, // 0
    {0x00, 0x08, 0x0C, 0x06, 0xFE, 0xFE, 0xFE, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
     0x00, 0x00, 0x60, 0x40, 0x7F, 0x7F, 0x7F, 0x7F, 0x40, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00}, // 1
    {0x00, 0x18, 0x1C, 0x1E, 0x1E, 0x0E, 0x0E, 0x8E, 0xCE, 0xEE, 0xFE, 0x7E, 0x3C, 0x18, 0x00,
     0x00, 0x00, 0x70, 0x78, 0x7C, 0x7E, 0x7F, 0x67, 0x63, 0x61, 0x60, 0x60, 0x70, 0x78, 0x00}, // 2
    {0x00, 0x10, 0x1C, 0x1E, 0x1E, 0xD6, 0xC6, 0xC6, 0xC6, 0xC6, 0xCE, 0x7E, 0x7C, 0x38, 0x00,
     0x00, 0x08, 0x38, 0x78, 0x78, 0x68, 0x60, 0x60, 0x60, 0x60, 0x71, 0x3F, 0x3E, 0x1C, 0x00}, // 3
    {0x00, 0x00, 0x00, 0x80, 0xC0, 0xE0, 0x70, 0x38, 0x1C, 0xFE, 0xFE, 0xFE, 0x00, 0x00, 0x00,
     0x00, 0x0E, 0x0F, 0x0F, 0x0D, 0x0C, 0x0C, 0x0C, 0x4C, 0x7F, 0x7F, 0x7F, 0x4C, 0x1E, 0x00}, // 4
    {0x00, 0x7E, 0xFE, 0xFE, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0xC6, 0x86, 0x06, 0x00, 0x00,
     0x00, 0x08, 0x38, 0x78, 0x78, 0x68, 0x60, 0x60, 0x60, 0x60, 0x7F, 0x7F, 0x3F, 0x00, 0x00}, // 5
    {0x00, 0xF0, 0xFC, 0xFE, 0x0E, 0x86, 0x86, 0x86, 0x86, 0x86, 0x8E, 0x0E, 0x0C, 0x00, 0x00,
     0x00, 0x1F, 0x3F, 0x73, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x7F, 0x3F, 0x1E, 0x00, 0x00}, // 6
    {0x00, 0x00, 0x0E, 0x0E, 0x0E, 0x06, 0x06, 0x86, 0xC6, 0xFE, 0xFE, 0x7E, 0x3E, 0x00, 0x00,
     0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x7F, 0x7F, 0x7F, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00}, // 7
    {0x00, 0x38, 0x7C, 0xFE, 0xCE, 0x86, 0x86, 0x86, 0x86, 0x86, 0xCE, 0xFE, 0x7C, 0x38, 0x00,
     0x00, 0x1C, 0x3E, 0x7F, 0x73, 0x61, 0x61, 0x61, 0x61, 0x61, 0x73, 0x7F, 0x3E, 0x1C, 0x00}, // 8
    {0x00, 0x78, 0xFC, 0xFE, 0xFE, 0x86, 0x86, 0x86, 0x86, 0xEE, 0xFE, 0xFE, 0xF8, 0x00, 0x00,
     0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x71, 0x79, 0x7D, 0x1F, 0x0F, 0x07, 0x03, 0x00, 0x00} // 9
};


/**
 * This function prints a single digit (0–9) for big digit
 * - First 15 bytes → upper 15-pixel height row
 * - Next 15 bytes → lower 15-pixel height row
 * @param digit  Index of digit to print (0–9). Values above 9 are ignored.
 * @param page   Starting page (0–7). This function prints on two pages: page and page+1.
 * @param col    Column position on GLCD (0–127 depending on controller).
 * @param chip   GLCD chip number (0 or 1 for displays).
 */
void GLCD_PrintDigit(uint8_t digit, uint8_t page, uint8_t col, uint8_t chip)
{
    GLCD_SetCursor(chip, page, col);
    for (uint8_t i = 0; i < 15; i++)
    {
        glcd_data_write(Untitled16x8[digit][i]);
    }
    GLCD_SetCursor(chip, page + 1, col);
    for (uint8_t i = 15; i < 30; i++)
    {
        glcd_data_write(Untitled16x8[digit][i]);
    }
}

/**
 * @brief  Print a two-digit number (00–99) on the GLCD.
 * @param page    Starting GLCD page for then digits.
 * @param col     Starting column
 * @param chip    GLCD chip select
 *
 * @note  This function split two digit number
 */
void GLCD_PrintTwoDigit(uint8_t number, uint8_t page, uint8_t col, uint8_t chip)
{
    if (number > 99)
        return;
    uint8_t tens = number / 10;
    uint8_t ones = number % 10;
    GLCD_PrintDigit(tens, page, col, chip);
    GLCD_PrintDigit(ones, page, col + 15, chip);
}

// this big hms chracter in front_page
unsigned char animationh[3][40] = {
    {0x00, 0x06, 0x02, 0xFE, 0xFE, 0xFE, 0xFE, 0x82, 0x86, 0x80, 0x80, 0x80, 0x86, 0x82,
     0xFE, 0xFE, 0xFE, 0xFE, 0x02, 0x06, 0x00, 0x60, 0x40, 0x7F, 0x7F, 0x7F, 0x7F, 0x41,
     0x61, 0x01, 0x01, 0x01, 0x61, 0x41, 0x7F, 0x7F, 0x7F, 0x7F, 0x40, 0x60}, // H
    {0x00, 0x06, 0x02, 0xFE, 0xFE, 0xFE, 0xFE, 0x06, 0x0C, 0x78, 0xF0, 0x78, 0x0C, 0x06,
     0xFE, 0xFE, 0xFE, 0xFE, 0x02, 0x06, 0x00, 0x60, 0x40, 0x7F, 0x7F, 0x7F, 0x7F, 0x40,
     0x60, 0x00, 0x00, 0x00, 0x60, 0x40, 0x7F, 0x7F, 0x7F, 0x7F, 0x40, 0x60}, // M
    {0x00, 0x70, 0xF8, 0xFC, 0xFE, 0x8E, 0x86, 0x86, 0x86, 0x86, 0x86, 0x86, 0x86, 0x86,
     0x86, 0x96, 0x1E, 0x1E, 0x1C, 0x10, 0x00, 0x04, 0x3C, 0x7D, 0x65, 0x61, 0x61, 0x61,
     0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x73, 0x7F, 0x7F, 0x3F, 0x1E, 0x00} // S
};

//this is box icon
unsigned char animation4[] = {
    0x30, 0x30, 0x3E, 0x3F, 0x3F, 0x30, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};


/**
 * @brief  Display animation for h and s the GLCD.
 *
 * This function takes a 40-byte array where:
 *   - bytes 0–19  → first 8-pixel row (page)
 *   - bytes 20–39 → second 8-pixel row (page + 1)
 *
 * @param[in] ptr_array  Pointer to a 40-byte bitmap array.
 * @param[in] page       GLCD page number
 * @param[in] col        Column position on GLCD.
 * @param[in] chip       GLCD chip select
 * @
 */
void Glcd_DisplayCharhms1(uint8_t* ptr_array, uint8_t page, uint8_t col, uint8_t chip)
{
    GLCD_SetCursor(chip, page, col);
    for (int i = 0; i < 20; i++)
    {
        glcd_data_write(ptr_array[i]);
    }
    GLCD_SetCursor(chip, page + 1, col);
    for (int i = 20; i < 40; i++)
    {
        glcd_data_write(ptr_array[i]);
    }
}

unsigned char animation[]  = {0x32, 0x4C, 0x00, 0x32, 0x4C, 0x00, 0x32, 0x4C, 0x00, 0x00, 0x00, 0x00};//0th frame
unsigned char animation1[] = {0x66, 0x18, 0x00, 0x66, 0x18, 0x00, 0x66, 0x18, 0x00, 0x00, 0x00, 0x00};//1th frame
unsigned char animation2[] = {0x4C, 0x32, 0x00, 0x4C, 0x32, 0x00, 0x4C, 0x32, 0x00, 0x00, 0x00, 0x00};//2th frame
unsigned char animation3[] = {0x18, 0x66, 0x00, 0x18, 0x66, 0x00, 0x18, 0x66, 0x00, 0x00, 0x00, 0x00};//3th frame
unsigned char animation5[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}; //clear all frame

//these combination all  animtion frames
unsigned char* frames[] = {animation, animation1, animation2, animation3, animation5};



/**@brief print  big hms font frame initall screen
 *
 * Bitmap layout mapping:
 *   - Bytes  0– 9 : Page `page`,     chip `chip`, columns starting at `col`
 *   - Bytes 10–19 : Page `page`,     chip 1,      columns starting at 0
 *   - Bytes 20–29 : Page `page + 1`, chip `chip`, columns starting at `col`
 *   - Bytes 30–39 : Page `page + 1`, chip 1,      columns starting at 0
 * @param[in] ptr_array  Pointer to a 40-byte buffer containing the bitmap.
 * @param[in] page       Starting GLCD page
 * @param[in] col        Starting column on the selected chip.
 * @param[in] chip       GLCD chip select
 *
 * @return None
 */
void Glcd_DisplayCharhms(unsigned char* ptr_array, uint8_t page, uint8_t col, uint8_t chip)
{
    int i;
    GLCD_SetCursor(chip, page, col);
    for (i = 0; i < 10; i++)
        glcd_data_write(ptr_array[i]);
    GLCD_SetCursor(1, page, 0);
    for (i = 10; i < 20; i++)
        glcd_data_write(ptr_array[i]);
    //------------------------------------------------------------
    GLCD_SetCursor(chip, page + 1, col);
    for (i = 20; i < 30; i++)
        glcd_data_write(ptr_array[i]);
    GLCD_SetCursor(1, page + 1, 0);
    for (i = 30; i < 40; i++)
        glcd_data_write(ptr_array[i]);
}

unsigned char icon[]                         = {0x00, 0x00, 0x70, 0x40, 0xE0, 0xE0, 0xE0, 0xE0,
                                                0xE0, 0xE0, 0xE0, 0xE0, 0xE0, 0x40, 0x70, 0x00}; // output icon
uint8_t       menu_index                     = 0; // 0 = CONTINUOUS, 1 = PULSE
uint8_t       g_u8_continous_trt_time        = 1;
uint8_t       g_u8_data_pos_intensity        = 1;
uint8_t       g_u8_buzzer_satus_con          = 0;
uint8_t       g_u8_data_pos_pulse            = 1;
uint8_t       g_u8_pulse_trt_time            = 1;
uint8_t       g_u8_toggle                    = 0;
uint8_t       g_u8_selected_field            = 0;
uint8_t       g_u8_pulse_counter             = 0;
uint8_t       g_u8_buzzer_done               = 0;
uint8_t       g_u8_sec_counter               = 0;
uint8_t       g_u8_running_mode              = 0;
uint8_t       g_u8_continous_backup_trt_time = 0;
uint8_t       g_u8_pulse_backup_trt_time     = 0;
uint8_t       g_u8_con_intensity             = 1;
uint8_t       g_u8_pulse_intensity           = 1;
int  main(void)
{

    /* USER CODE BEGIN 1 */

    /* USER CODE END 1 */

    /* MCU Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();

    /* USER CODE BEGIN Init */

    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */

    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_TIM3_Init();
    MX_TIM14_Init();
    MX_TIM1_Init();
    MX_TIM16_Init();
    //--------------------------------------------
    TIM3->PSC  = 0;
    TIM3->ARR  = 46; // 23
    TIM3->CCR1 = 21; // 11
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);  //here we setting 1mhz with  45 % duty_cycle
    //-----------------------------------------------
    TIM14->PSC = 0;
    TIM14->ARR = 2970; // 23   //here we setting 16khz  for intensity variation
    //------------------------------------------
    TIM1->PSC = 47;
    TIM1->ARR = 981;  //here we setting  100hz for pulse (1 t0 4 variation)
    lcd_init();
    clear();
    Glcd_DisplayCharhms(animationh[0], 1, 54, 0); // h
    Glcd_DisplayCharhms(animationh[1], 3, 54, 0); // m
    Glcd_DisplayCharhms(animationh[2], 5, 54, 0); // s
    uint8_t blank_char[40] = {0};

    for (uint8_t step = 0; step < 40; step++)
    {
        uint8_t pos_h = (step < 33) ? step : 33;
        uint8_t pos_s = (step < 30) ? (40 - step) : 10;
        if (step > 0)
        {
            if (step <= 35)
            {
                Glcd_DisplayCharhms1(blank_char, 3, pos_h - 1, 0);
            }
            if (step <= 30)
            {
                Glcd_DisplayCharhms1(blank_char, 3, pos_s + 1, 1);
            }
        }
        Glcd_DisplayCharhms1(animationh[0], 3, pos_h, 0); // h
        Glcd_DisplayCharhms1(animationh[2], 3, pos_s, 1); // s
        HAL_Delay(10);
    }

    print_1();  // animation line by line
    print_2();
    print_3();
    print_4();
    print_5();
    print_6();
    print_7();
    print_8();
    print_9();
    print_10();
    print_11();
    print_12();
    HAL_Delay(500);
    clear();
    HAL_Delay(100);
    lcd_string("WELCOME", 0, 10, 0);
    lcd_string("TO", 2, 45, 0);
    HAL_Delay(10);
    Glcd_DisplayCharspcial1(special[0], 4, 24, 0); // s chracter
    Glcd_DisplayCharspcial1(special[7], 4, 37, 0); // p chracter
    GLCD_SetCursor(0, 6, 37);
    for (uint8_t i = 0; i < 10; i++)
    {
        glcd_data_write(animation4[i]);
        HAL_Delay(10);
    }
    Glcd_DisplayCharspcial1(special[3], 4, 50, 0); // 221o
    Glcd_DisplayCharspcial1(special[1], 4, 0, 1);  // t
    Glcd_DisplayCharspcial1(special[2], 4, 10, 1); // c
    Glcd_DisplayCharspcial1(special[6], 4, 21, 1); // u
    Glcd_DisplayCharspcial1(special[5], 4, 32, 1); // r
    Glcd_DisplayCharspcial1(special[4], 4, 45, 1); // e
    lcd_string("(LONGWAVE)", 7, 50, 0);
    HAL_Delay(500);
    clear();
    //------------------------------------------------------------------------
    lcd_string("MENU", 0, 45, 0);
    lcd_string("1.CONTINUOUG", 2, 0, 1);
    lcd_string("2.PULSEK", 3, 0, 0);
    HAL_GPIO_WritePin(GPIOF, con_pulse_Pin, GPIO_PIN_RESET);
    while (1)
    {
        /* USER CODE END WHILE */
        if (UP_KEY && HAL_GPIO_ReadPin(GPIOB, Down_key_Pin) == 1)
        {
            menu_index = 0; // menu section for
            lcd_string("1.CONTINUOUG", 2, 0, 1);
            lcd_string("2.PULSEK", 3, 0, 0);
            buzzer(200);
        }
        if (DOWN_KEY && HAL_GPIO_ReadPin(GPIOB, up_Key_Pin) == 1)
        {
            menu_index = 1; // menu section for pulse
            lcd_string("1.CONTINUOUG", 2, 0, 0);
            lcd_string("2.PULSEK", 3, 0, 1);
            buzzer(200);
        }
        if (SELECT_KEY)
        {
            buzzer(200);
            clear();
            if (menu_index == 0) // CONTINUOUS
            {
                lcd_string("CONTINUOUS", 0, 30, 0);
                lcd_string("[NTENSITY", 2, 0, 0);
                lcd_string("TRT.TIME", 2, 70, 0);
                lcd_string("PRESS START QEY", 7, 15, 0); // k insead of q because of highlight
                char buf1[3];
                char buf[3];
                buf1[0] = (g_u8_con_intensity / 10) + '0';
                buf1[1] = (g_u8_con_intensity % 10) + '0';
                buf1[2] = '\0';
                buf[0]  = (g_u8_continous_trt_time / 10) + '0';
                buf[1]  = (g_u8_continous_trt_time % 10) + '0';
                buf[2]  = '\0';
                lcd_string(buf1, 4, 19, 1); // printing intensity_time
                lcd_string(buf, 4, 90, 0);  // printing treatment_time
                while (1)
                {
                    if (MENU_KEY)
                    {
                        buzzer(200);
                        clear();
                        lcd_string("MENU", 0, 45, 0);
                        lcd_string("1.CONTINUOUG", 2, 0, 1);
                        lcd_string("2.PULSEK", 3, 0, 0);
                        g_u8_toggle             = 0;
                        menu_index              = 0;
                        g_u8_continous_trt_time = 1;
                        g_u8_con_intensity      = 1;
                        break;
                    }
                    /*---------------- SELECT KEY ----------------*/
                    if (SELECT_KEY)
                    {
                        HAL_Delay(150);
                        g_u8_toggle++;
                        if (g_u8_toggle > 1)
                            g_u8_toggle = 0; // only 0 and 1 allowed
                        buzzer(150);

                        if (g_u8_toggle == 0) //this with select option with internsity and treatment
                        {
                            // highlight TIME
                            lcd_string(buf, 4, 90, 0);
                            lcd_string(buf1, 4, 19, 1);
                            lcd_string("PRESS START QEY", 7, 15, 0);
                        }
                        else
                        {
                            // highlight INTENSITY
                            lcd_string(buf, 4, 90, 1);
                            lcd_string(buf1, 4, 19, 0);
                            lcd_string("PRESS START QEY", 7, 15, 0);
                        }
                        while (SELECT_KEY)
                            ; // wait for release
                    }
                    /*---------------- UP KEY ----------------*/
                    if (UP_KEY)
                    {
                        HAL_Delay(100);

                        if (g_u8_toggle == 0)
                        {
                            if (g_u8_con_intensity < 15)
                            {
                                g_u8_con_intensity++;
                                buzzer(30);
                            }
                            else
                                buzzer(10);

                            buf1[0] = (g_u8_con_intensity / 10) + '0';
                            buf1[1] = (g_u8_con_intensity % 10) + '0';
                            buf1[2] = '\0';

                            lcd_string(buf, 4, 90, 0);
                            lcd_string(buf1, 4, 19, 1);
                        }
                        else // TIME selected
                        {
                            if (g_u8_continous_trt_time < 99)
                            {
                                g_u8_continous_trt_time++;
                                buzzer(30);
                            }
                            else
                            buzzer(10);
                            buf[0] = (g_u8_continous_trt_time / 10) + '0';
                            buf[1] = (g_u8_continous_trt_time % 10) + '0';
                            buf[2] = '\0';

                            lcd_string(buf, 4, 90, 1);
                            lcd_string(buf1, 4, 19, 0);
                        }
                    }
                    if (DOWN_KEY)
                    {
                        HAL_Delay(100);

                        if (g_u8_toggle == 0) // INTENSITY selected
                        {
                            if (g_u8_con_intensity > 1)
                            {
                                g_u8_con_intensity--;
                                buzzer(30);
                            }
                            else
                                buzzer(10);

                            buf1[0] = (g_u8_con_intensity / 10) + '0';
                            buf1[1] = (g_u8_con_intensity % 10) + '0';
                            buf1[2] = '\0';

                            lcd_string(buf1, 4, 19, 1);
                            lcd_string(buf, 4, 90, 0);
                        }
                        else // TIME selected
                        {
                            if (g_u8_continous_trt_time > 1)
                            {
                                g_u8_continous_trt_time--;
                                buzzer(30);
                            }
                            else

                                buzzer(10);
                            buf[0] = (g_u8_continous_trt_time / 10) + '0';
                            buf[1] = (g_u8_continous_trt_time % 10) + '0';
                            buf[2] = '\0';
                            lcd_string(buf, 4, 90, 1);
                            lcd_string(buf1, 4, 19, 0);
                        }
                    }
                    if (START_STOP_KEY)
                    {
                        buzzer(200);
                        HAL_Delay(50);
                        while (START_STOP_KEY)
                            ;
                        clear();
                        g_u8_data_pos_intensity        = g_u8_con_intensity; // now are changeing here with inital intersity value
                        g_u8_continous_backup_trt_time = g_u8_continous_trt_time;
                        uint32_t last_frame_time       = HAL_GetTick();
                        uint8_t  frame_index           = 0;
                        lcd_string("CONTINUOUS", 0, 30, 0);
                        lcd_string("[NTENSITY", 4, 0, 0);
                        lcd_string("TRT.TIME", 4, 70, 0);
                        lcd_string("PRESS STOP QEY", 7, 15, 0);
                        GLCD_SetCursor(0, 2, 60);
                        Glcd_DisplayChar_icon((char*)icon);
                        HAL_GPIO_WritePin(GPIOF, con_pulse_Pin, GPIO_PIN_SET);
                        select_intensity(1);
                        HAL_TIM_PWM_Start(&htim14, TIM_CHANNEL_1);
                        __HAL_TIM_SET_COUNTER(&htim16, 0);
                        g_u8_sec_counter  = 0; // reset internal from isr second counter
                        g_u8_buzzer_done  = 0;
                        g_u8_running_mode = 1; // continuous mode just fixing running
                        HAL_TIM_Base_Start_IT(&htim16); // start pwm intensity  for internsity
                        select_intensity(g_u8_data_pos_intensity); //on intensity with default  start
                        uint32_t counter=0;
                     while (1)
                        {
                         if(counter>50)
                         {  //this to update ever time counter reaches the 50 because when user unplug the probe during output time thier is noise .noise make display effect
                          counter=0;
	                      delay(50);
	                      HAL_GPIO_WritePin(GPIOA, LCD_RST_Pin, GPIO_PIN_SET);
	                      delay(10);
	//clear();
	                      delay(50);
                          glcd_select_page0();
                          glcd_cmd_Write(0x3f);
                          delay(50);
                          glcd_select_page1();
                          glcd_cmd_Write(0x3f);
                          delay(50);
                          glcd_select_page0();
                          glcd_cmd_Write(0xc0);
                          delay(50);
                          glcd_select_page1();
                          glcd_cmd_Write(0xc0);
                          delay(50);
                          lcd_string("CONTINUOUS", 0, 30, 0);
                          lcd_string("[NTENSITY", 4, 0, 0);
                          lcd_string("TRT.TIME", 4, 70, 0);
                          lcd_string("PRESS STOP QEY", 7, 15, 0);
                          GLCD_SetCursor(0, 2, 60);
                         }
                         else
                         {
                         counter++;

                         }
                            GLCD_PrintTwoDigit(g_u8_data_pos_intensity, 5, 18, 0); // intensity
                            GLCD_PrintTwoDigit(g_u8_continous_trt_time, 5, 23, 1); // treatment time
                            if (UP_KEY)
                            {
                                HAL_Delay(100);
                                if (UP_KEY)
                                {
                                    if (g_u8_data_pos_intensity < 15)
                                    {
                                        g_u8_data_pos_intensity++;
                                        select_intensity(g_u8_data_pos_intensity);
                                        buzzer(30);
                                    }
                                    else
                                    {
                                        buzzer(10);
                                    }
                                    HAL_Delay(70);
                                }
                            }
                            if (DOWN_KEY)
                            {
                                HAL_Delay(100);
                                if (DOWN_KEY)
                                {
                                    if (g_u8_data_pos_intensity > 1)
                                    {
                                        g_u8_data_pos_intensity--;
                                        buzzer(30);
                                        select_intensity(g_u8_data_pos_intensity);
                                    }
                                    else
                                    {
                                        buzzer(10);
                                    }
                                    HAL_Delay(70);
                                }
                            }
                            if (g_u8_continous_trt_time != 0) // aniamtion
                            {
                                if (HAL_GetTick() - last_frame_time >= 500)
                                {
                                    GLCD_SetCursor(1, 3, 0);
                                    Glcd_DisplayChar_animations((char*)frames[frame_index]);
                                    GLCD_SetCursor(1, 3, 3);
                                    Glcd_DisplayChar_animations((char*)frames[frame_index]);
                                    GLCD_SetCursor(1, 3, 6);
                                    Glcd_DisplayChar_animations((char*)frames[frame_index]);
                                    frame_index = (frame_index + 1) % 5; // animation frame variation
                                    last_frame_time += 500;
                                }
                            }
                            else
                            {
                                GLCD_PrintTwoDigit(g_u8_continous_trt_time, 5, 23, 1);
                                HAL_TIM_Base_Stop_IT(&htim16);            // treatment_time
                                HAL_TIM_PWM_Stop(&htim14, TIM_CHANNEL_1); // pwm intensity variation for internsity
                                HAL_GPIO_WritePin(GPIOF, con_pulse_Pin, GPIO_PIN_RESET);
                                if (g_u8_buzzer_done == 0)                // run only once
                                {
                                    for (uint8_t i = 0; i < 8; i++)
                                    {
                                        HAL_GPIO_WritePin(GPIOF, BUZZER_Pin, GPIO_PIN_SET);
                                        for (uint16_t t = 0; t < 500; t++)
                                        {
                                            if (START_STOP_KEY)
                                                break;
                                            HAL_Delay(1);
                                        }
                                        if (START_STOP_KEY)
                                            break;
                                        /* -------- Buzzer OFF (500 ms) -------- */
                                        HAL_GPIO_WritePin(GPIOF, BUZZER_Pin, GPIO_PIN_RESET);
                                        for (uint16_t t = 0; t < 500; t++)
                                        {
                                            if (START_STOP_KEY)
                                                break;
                                            HAL_Delay(1);
                                        }
                                        if (START_STOP_KEY)
                                            break;
                                    }
                                    HAL_GPIO_WritePin(GPIOF, BUZZER_Pin, GPIO_PIN_RESET);
                                    g_u8_buzzer_done = 1;
                                }
                            }
                            if (START_STOP_KEY)
                            {
                                HAL_TIM_Base_Stop_IT(&htim16);
                                g_u8_running_mode       = 0;
                                g_u8_sec_counter        = 0;
                                g_u8_continous_trt_time = g_u8_continous_backup_trt_time;
                                buzzer(200);
                                HAL_Delay(50);
                                while (START_STOP_KEY)
                                    ;
                                HAL_TIM_PWM_Stop(&htim14, TIM_CHANNEL_1);
                                HAL_GPIO_WritePin(GPIOF, con_pulse_Pin, GPIO_PIN_RESET);
                                g_u8_con_intensity    = g_u8_con_intensity;
                                g_u8_buzzer_satus_con = 0;
                                clear();
                                lcd_string("CONTINUOUS", 0, 30, 0);
                                lcd_string("01", 4, 19, 0);
                                lcd_string("[NTENSITY", 2, 0, 0);
                                lcd_string("TRT.TIME", 2, 70, 0);
                                lcd_string("PRESS START QEY", 7, 15, 0);
                                buf[0]  = (g_u8_continous_trt_time / 10) + '0';
                                buf[1]  = (g_u8_continous_trt_time % 10) + '0';
                                buf1[0] = (g_u8_con_intensity / 10) + '0';
                                buf1[1] = (g_u8_con_intensity % 10) + '0';
                                buf1[2] = '\0';
                                lcd_string(buf1, 4, 19, 1);
                                buf[2] = '\0';
                                lcd_string(buf, 4, 90, 0);
                                g_u8_buzzer_done = 0;
                                g_u8_toggle      = 0;
                                break;
                            }
                        }
                    }
                }
            }
            else if (menu_index == 1) // PULSE
            {
                lcd_string("PULSED", 0, 45, 0);
                lcd_string("PULSE", 2, 5, 0);
                lcd_string("TRT.TIME", 2, 70, 0);
                lcd_string("INTENSITY", 5, 35, 0);
                lcd_string("01", 6, 61, 0);
                lcd_string("PRESS START QEY", 7, 15, 0);
                char pule_buf[3];
                char treat_buf[3];
                char pulse_buf1[3];
                pulse_buf1[0] = (g_u8_pulse_intensity / 10) + '0';
                pulse_buf1[1] = (g_u8_pulse_intensity % 10) + '0';
                pulse_buf1[2] = '\0';
                pule_buf[0]   = (g_u8_data_pos_pulse / 10) + '0';
                pule_buf[1]   = (g_u8_data_pos_pulse % 10) + '0';
                pule_buf[2]   = '\0';
                treat_buf[0]  = (g_u8_pulse_trt_time / 10) + '0';
                treat_buf[1]  = (g_u8_pulse_trt_time % 10) + '0';
                treat_buf[2]  = '\0';
                lcd_string(pule_buf, 3, 15, 1);
                lcd_string(treat_buf, 3, 90, 0);
                lcd_string(pulse_buf1, 6, 61, 0);
                while (1)
                {
                    if (SELECT_KEY)
                    {
                        //  HAL_Delay(150);
                        g_u8_selected_field++;        //g_u8_selected_field is different field
                        if (g_u8_selected_field > 2)
                            g_u8_selected_field = 0;
                        if (g_u8_selected_field == 0)
                        {
                            lcd_string(pule_buf, 3, 15, 1); //g_u8_selected_field=0 pulse is highlight
                            lcd_string(treat_buf, 3, 90, 0);
                            lcd_string(pulse_buf1, 6, 61, 0);
                            buzzer(30);
                            HAL_Delay(100);
                        }
                        else if (g_u8_selected_field == 1)
                        {
                            lcd_string(pule_buf, 3, 15, 0);
                            lcd_string(treat_buf, 3, 90, 1); //g_u8_selected_field=1 treatment_time  is highlight
                            lcd_string(pulse_buf1, 6, 61, 0);
                            buzzer(30);
                            HAL_Delay(100);
                        }
                        else if (g_u8_selected_field == 2)
                        {
                            lcd_string(pule_buf, 3, 15, 0);
                            lcd_string(treat_buf, 3, 90, 0);
                            lcd_string(pulse_buf1, 6, 61, 1); //g_u8_selected_field=2 intensity   is highlight
                            buzzer(30);
                            HAL_Delay(100);
                        }
                        while (SELECT_KEY)
                            ; // wait release
                    }
                    if (UP_KEY)
                    {
                        if (g_u8_selected_field == 0) // PULSE
                        {
                            if (g_u8_data_pos_pulse < 4)
                            {
                                g_u8_data_pos_pulse++;
                                buzzer(30);
                            }
                            else
                            {
                                buzzer(5);
                            }
                            HAL_Delay(100);
                            pule_buf[0] = (g_u8_data_pos_pulse / 10) + '0';
                            pule_buf[1] = (g_u8_data_pos_pulse % 10) + '0';
                            lcd_string(pule_buf, 3, 15, 1);
                            lcd_string(treat_buf, 3, 90, 0);
                            lcd_string(pulse_buf1, 6, 61, 0);
                        }
                        else if (g_u8_selected_field == 1) // TRT.TIME
                        {
                            if (g_u8_pulse_trt_time < 99)
                            {
                                g_u8_pulse_trt_time++;
                                buzzer(30);
                            }
                            else
                            {
                                buzzer(5);
                            }
                            HAL_Delay(100);
                            treat_buf[0] = (g_u8_pulse_trt_time / 10) + '0';
                            treat_buf[1] = (g_u8_pulse_trt_time % 10) + '0';
                            lcd_string(pule_buf, 3, 15, 0);
                            lcd_string(treat_buf, 3, 90, 1);
                            lcd_string(pulse_buf1, 6, 61, 0);
                        }

                        else if (g_u8_selected_field == 2)
                        {
                            if (g_u8_pulse_intensity < 15)
                            {
                                g_u8_pulse_intensity++;
                                buzzer(30);
                            }
                            else
                            {
                                buzzer(5);
                            }
                            HAL_Delay(100);
                            pulse_buf1[0] = (g_u8_pulse_intensity / 10) + '0';
                            pulse_buf1[1] = (g_u8_pulse_intensity % 10) + '0';
                            lcd_string(pule_buf, 3, 15, 0);
                            lcd_string(treat_buf, 3, 90, 0);
                            lcd_string(pulse_buf1, 6, 61, 1);
                        }
                    }
                    if (DOWN_KEY)
                    {
                        if (g_u8_selected_field == 0) // PULSE
                        {
                            if (g_u8_data_pos_pulse > 1)
                            {
                                g_u8_data_pos_pulse--;
                                buzzer(30);
                            }
                            else
                            {
                                buzzer(5);
                            }
                            HAL_Delay(100);
                            pule_buf[0] = (g_u8_data_pos_pulse / 10) + '0';
                            pule_buf[1] = (g_u8_data_pos_pulse % 10) + '0';
                            lcd_string(pule_buf, 3, 15, 1);
                            lcd_string(treat_buf, 3, 90, 0);
                            lcd_string(pulse_buf1, 6, 61, 0);
                        }
                        else if (g_u8_selected_field == 1) // TRT.TIME
                        {
                            if (g_u8_pulse_trt_time > 1)
                            {
                                g_u8_pulse_trt_time--;
                                buzzer(30);
                            }
                            else
                            {
                                buzzer(10);
                            }
                            HAL_Delay(100);
                            treat_buf[0] = (g_u8_pulse_trt_time / 10) + '0';
                            treat_buf[1] = (g_u8_pulse_trt_time % 10) + '0';
                            lcd_string(pule_buf, 3, 15, 0);
                            lcd_string(treat_buf, 3, 90, 1);
                            lcd_string(pulse_buf1, 6, 61, 0);
                        }
                        else if (g_u8_selected_field == 2)
                        {
                            if (g_u8_pulse_intensity > 1)
                            {
                                g_u8_pulse_intensity--;
                                buzzer(30);
                            }
                            else
                            {
                                buzzer(5);
                            }
                            HAL_Delay(100);
                            pulse_buf1[0] = (g_u8_pulse_intensity / 10) + '0';
                            pulse_buf1[1] = (g_u8_pulse_intensity % 10) + '0';
                            lcd_string(pule_buf, 3, 15, 0);
                            lcd_string(treat_buf, 3, 90, 0);
                            lcd_string(pulse_buf1, 6, 61, 1);
                        }
                    }
                    if (START_STOP_KEY)
                    {
                        buzzer(200);
                        HAL_Delay(50);
                        while (START_STOP_KEY)
                            ;
                        clear();
                        g_u8_data_pos_intensity    = g_u8_pulse_intensity;
                        g_u8_sec_counter           = 0;
                        g_u8_pulse_backup_trt_time = g_u8_pulse_trt_time;
                        uint32_t last_frame_time   = HAL_GetTick();
                        uint8_t  frame_index       = 0;
                        lcd_string("PULSED", 0, 45, 0);
                        lcd_string("[NTENSITY", 4, 0, 0);
                        lcd_string("TRT.TIME", 4, 70, 0);
                        lcd_string("PRESS STOP QEY", 7, 15, 0);
                        lcd_string("PULSE", 2, 4, 0);
                        lcd_string("a", 2, 40, 0);
                        GLCD_SetCursor(0, 2, 60);
                        Glcd_DisplayChar_icon((char*)icon);
                        char buf[2];
                        buf[0] = g_u8_data_pos_pulse + '0';
                        buf[1] = '\0';
                        lcd_string("0", 2, 43, 0);
                        lcd_string(buf, 2, 50, 0);
                        g_u8_pulse_counter = 0;
                        HAL_TIM_Base_Start_IT(&htim1); // pulse 1 to 4
                        select_intensity(1);
                        HAL_TIM_PWM_Start(&htim14, TIM_CHANNEL_1);
                        __HAL_TIM_SET_COUNTER(&htim16, 0);
                        g_u8_sec_counter  = 0;
                        g_u8_buzzer_done  = 0;
                        g_u8_running_mode = 2; // pulse mode running
                        HAL_TIM_Base_Start_IT(&htim16);
                        select_intensity(g_u8_data_pos_intensity);
                        // HAL_Delay(5);
                        uint32_t counter=0;
                        while (1)
                        {
                         if(counter>50)
                         {  //this to update ever time counter reaches the 50 because when user unplug the probe during output time thier is noise .noise make display effect
                          counter=0;
	                      delay(50);
	                      HAL_GPIO_WritePin(GPIOA, LCD_RST_Pin, GPIO_PIN_SET);
	                      delay(10);
	//clear();
	                      delay(50);
                          glcd_select_page0();
                          glcd_cmd_Write(0x3f);
                          delay(50);
                          glcd_select_page1();
                          glcd_cmd_Write(0x3f);
                          delay(50);
                          glcd_select_page0();
                          glcd_cmd_Write(0xc0);
                          delay(50);
                          glcd_select_page1();
                          glcd_cmd_Write(0xc0);
                          delay(50);
                          lcd_string("PULSED", 0, 45, 0);
                          lcd_string("[NTENSITY", 4, 0, 0);
                          lcd_string("TRT.TIME", 4, 70, 0);
                          lcd_string("PRESS STOP QEY", 7, 15, 0);
                          lcd_string("PULSE", 2, 4, 0);
                          lcd_string("a", 2, 40, 0);
                          GLCD_SetCursor(0, 2, 60);
                         }
                         else
                         {
                              counter++;

                         }
                            GLCD_PrintTwoDigit(g_u8_data_pos_intensity, 5, 18, 0); // intensity
                            GLCD_PrintTwoDigit(g_u8_pulse_trt_time, 5, 23, 1);     // treatment time
                            if (UP_KEY)
                            {
                                HAL_Delay(100);
                                if (UP_KEY)
                                {
                                    if (g_u8_data_pos_intensity < 15)
                                    { // limit
                                        g_u8_data_pos_intensity++;
                                        buzzer(30);
                                        select_intensity(g_u8_data_pos_intensity);
                                    }
                                    else
                                    {
                                        buzzer(10);
                                    }

                                    HAL_Delay(70);
                                }
                            }
                            if (g_u8_pulse_trt_time != 0)
                            {
                                if (HAL_GetTick() - last_frame_time >= 500)
                                {
                                    GLCD_SetCursor(1, 3, 0);
                                    Glcd_DisplayChar_animations((char*)frames[frame_index]);
                                    GLCD_SetCursor(1, 3, 3);
                                    Glcd_DisplayChar_animations((char*)frames[frame_index]);
                                    GLCD_SetCursor(1, 3, 6);
                                    Glcd_DisplayChar_animations((char*)frames[frame_index]);
                                    frame_index = (frame_index + 1) % 5; // animation frame variation
                                    last_frame_time += 500;
                                }
                            }
                            else
                            {
                                GLCD_PrintTwoDigit(g_u8_pulse_trt_time, 5, 23, 1);
                                HAL_TIM_Base_Stop_IT(&htim1);
                                HAL_TIM_Base_Stop_IT(&htim16);
                                HAL_TIM_PWM_Stop(&htim14, TIM_CHANNEL_1);
                                HAL_GPIO_WritePin(GPIOF, con_pulse_Pin, GPIO_PIN_RESET);
                                if (g_u8_buzzer_done == 0) // run only once
                                {
                                    for (uint8_t i = 0; i < 8; i++)
                                    {
                                        HAL_GPIO_WritePin(GPIOF, BUZZER_Pin, GPIO_PIN_SET);
                                        for (uint16_t t = 0; t < 500; t++)
                                        {
                                            if (START_STOP_KEY)
                                                break;
                                            HAL_Delay(1);
                                        }
                                        if (START_STOP_KEY)
                                            break;
                                        /* -------- Buzzer OFF (500 ms) -------- */
                                        HAL_GPIO_WritePin(GPIOF, BUZZER_Pin, GPIO_PIN_RESET);
                                        for (uint16_t t = 0; t < 500; t++)
                                        {
                                            if (START_STOP_KEY)
                                                break;
                                            HAL_Delay(1);
                                        }
                                        if (START_STOP_KEY)
                                            break;
                                    }
                                    HAL_GPIO_WritePin(GPIOF, BUZZER_Pin, GPIO_PIN_RESET);
                                    g_u8_buzzer_done = 1;
                                }
                            }
                            if (DOWN_KEY)
                            {
                                HAL_Delay(100);
                                if (DOWN_KEY)
                                {
                                    if (g_u8_data_pos_intensity > 1)
                                    {
                                        g_u8_data_pos_intensity--;
                                        buzzer(30);
                                        select_intensity(g_u8_data_pos_intensity);
                                    }
                                    else
                                    {
                                        buzzer(10);
                                    }
                                    HAL_Delay(70);
                                }
                            }
                            if (START_STOP_KEY)
                            {
                                HAL_TIM_Base_Stop_IT(&htim16);
                                g_u8_running_mode = 0;
                                HAL_TIM_Base_Stop_IT(&htim1);
                                HAL_TIM_PWM_Stop(&htim14, TIM_CHANNEL_1);
                                g_u8_sec_counter     = 0;
                                g_u8_pulse_counter   = 0;
                                g_u8_buzzer_done     = 0;
                                g_u8_pulse_trt_time  = g_u8_pulse_backup_trt_time;
                                g_u8_pulse_intensity = g_u8_pulse_intensity;
                                HAL_Delay(50);
                                buzzer(200);
                                while (START_STOP_KEY)
                                    ;
                                clear();
                                // buzzer(50);
                                // HAL_TIM_Base_Stop_IT(&htim3);
                                g_u8_selected_field = 0;
                                pule_buf[0]         = (g_u8_data_pos_pulse / 10) + '0';
                                pule_buf[1]         = (g_u8_data_pos_pulse % 10) + '0';
                                pule_buf[2]         = '\0';
                                treat_buf[0]        = (g_u8_pulse_trt_time / 10) + '0';
                                treat_buf[1]        = (g_u8_pulse_trt_time % 10) + '0';
                                treat_buf[2]        = '\0';
                                pulse_buf1[0]       = (g_u8_pulse_intensity / 10) + '0';
                                pulse_buf1[1]       = (g_u8_pulse_intensity % 10) + '0';
                                pulse_buf1[2]       = '\0';
                                lcd_string(pulse_buf1, 6, 61, 0);
                                lcd_string(pule_buf, 3, 15, 1);
                                lcd_string(treat_buf, 3, 90, 0);
                                lcd_string("PULSED", 0, 45, 0);
                                lcd_string("PULSE", 2, 5, 0);
                                lcd_string("TRT.TIME", 2, 70, 0);
                                lcd_string("INTENSITY", 5, 35, 0);
                                lcd_string("PRESS START QEY", 7, 15, 0);
                                HAL_GPIO_WritePin(GPIOF, con_pulse_Pin, GPIO_PIN_RESET);
                                break;
                            }
                        }
                    }
                    if (MENU_KEY)
                    {
                        clear();
                        buzzer(200);
                        g_u8_continous_backup_trt_time = 0;
                        g_u8_pulse_backup_trt_time     = 0;
                        g_u8_data_pos_pulse            = 1;
                        g_u8_pulse_trt_time            = 1;
                        g_u8_sec_counter               = 0;
                        g_u8_buzzer_done               = 0;
                        g_u8_selected_field            = 0;
                        g_u8_pulse_intensity           = 1;
                        lcd_string("MENU", 0, 45, 0);
                        lcd_string("1.CONTINUOUG", 2, 0, 0);
                        lcd_string("2.PULSEK", 3, 0, 1);
                        menu_index = 1;
                        break;
                    }
                }
            }
        }
    }
}


//this common function  for all timers_irq  here we using two timer TIM1 for pulse variation(1 to 4)  TIM16 for intensity variation (1 to 15)
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
    // we tigger irq in every 1ms here
    if (htim->Instance == TIM1)
    {
        g_u8_pulse_counter++; // here we we counting how may irq triggers
        // here total time period is 10ms f=1/t =1/100 =0.001s =0.01*1000 = 10ms totaltime_period=10ms
        if (g_u8_pulse_counter <=
            g_u8_data_pos_pulse) // g_u8_data_pos_pulse tells how many milliseconds the output must stay ON.
            HAL_GPIO_WritePin(GPIOF, con_pulse_Pin, GPIO_PIN_SET); // how long to turn on
        else
            HAL_GPIO_WritePin(GPIOF, con_pulse_Pin, GPIO_PIN_RESET);
        // Reset every 10 ms (100 Hz cycle)
        if (g_u8_pulse_counter >= 10) // if irq reach 10 then reset  because total   time is 10ms
            g_u8_pulse_counter = 0;
    }
    if (htim->Instance == TIM16)
    {
        g_u8_sec_counter++;
        if (g_u8_sec_counter >= 60)
        {
            g_u8_sec_counter = 0;

            if (g_u8_running_mode == 1)  // in this code we using same irq to define the which  mode you currently running  decrement the treatment_time
            {
                if (g_u8_continous_trt_time > 0)
                {

                    g_u8_continous_trt_time--; //continous mode treatment_time
                }
            }
            else if (g_u8_running_mode == 2)
            {
                if (g_u8_pulse_trt_time > 0)
                {
                    g_u8_pulse_trt_time--; //pulse mode treatment_time
                }
            }
        }
    }
}


/**
 * @brief   Set the PWM intensity (duty cycle) for 16 kHz output.
 *
 * This function limits the input duty cycle between 1 and 15, bsaed on our need
 * and then maps it to the timer's auto-reload value (ARR)
 * to generate a PWM signal at 16 kHz on TIM14 CH1.
 *
 * @param duty_cycle
 *      Intensity level from 1 to 15
 *      - 1  → lowest intensity
 *      - 15 → highest intensity
 *
 * @note
 *      The compare value (CCR) is calculated as:
 *      `CCR = (ARR * duty_cycle) / 15`
 *
 * @return  None
 */
void select_intensity(uint8_t duty_cycle)
{
    if (duty_cycle < 1)
    {
        duty_cycle = 1;
    }
    if (duty_cycle > 15)
    {
        duty_cycle = 15;
    }

    uint16_t ARR = __HAL_TIM_GET_AUTORELOAD(&htim14);
    uint16_t CCR = (ARR * duty_cycle) / 15;    /* Map intensity to duty cycle */

    if (CCR >= ARR)
    {
        CCR = ARR + 1;
    }

    __HAL_TIM_SET_COMPARE(&htim14, TIM_CHANNEL_1, CCR);
}

/**
 * @brief  Generate a buzzer beep for a specified duration.
 *
 * This function turns ON the buzzer, waits for the specified
 * number of milliseconds, and then turns it OFF.
 *
 * @param  value  Duration of the buzzer ON time in milliseconds.
 *
 * @return None
 */
void buzzer(uint16_t value)
{
    HAL_GPIO_WritePin(GPIOF, BUZZER_Pin, GPIO_PIN_SET);
    HAL_Delay(value);
    HAL_GPIO_WritePin(GPIOF, BUZZER_Pin, GPIO_PIN_RESET);
}


/**
 * @brief  Toggle the buzzer ON and OFF with equal delay.
 *
 * This function turns the buzzer ON, waits for the specified
 * duration in milliseconds, turns it OFF, and waits again for
 *
 * @return None
 */
void buzzer_toggle(uint16_t value)
{
    HAL_GPIO_WritePin(GPIOF, BUZZER_Pin, GPIO_PIN_SET);
    HAL_Delay(value);

    HAL_GPIO_WritePin(GPIOF, BUZZER_Pin, GPIO_PIN_RESET);
    HAL_Delay(value);
}


/**
 * @brief  Turn OFF the buzzer output.
 *
 * This function drives the buzzer GPIO pin to logic LOW,
 * ensuring the buzzer is fully deactivated.
 * @return None
 */
void buzzer_off(void)
{
    HAL_GPIO_WritePin(GPIOF, BUZZER_Pin, GPIO_PIN_RESET);
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Initializes the RCC Oscillators according to the specified parameters
     * in the RCC_OscInitTypeDef structure.
     */
    RCC_OscInitStruct.OscillatorType      = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState            = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState        = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource       = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLMUL          = RCC_PLL_MUL12;
    RCC_OscInitStruct.PLL.PREDIV          = RCC_PREDIV_DIV1;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
     */
    RCC_ClkInitStruct.ClockType      = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1;
    RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
    {
        Error_Handler();
    }
}


/**
 * @brief TIM1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM1_Init(void)
{

    /* USER CODE BEGIN TIM1_Init 0 */

    /* USER CODE END TIM1_Init 0 */

    TIM_ClockConfigTypeDef  sClockSourceConfig = {0};
    TIM_MasterConfigTypeDef sMasterConfig      = {0};

    /* USER CODE BEGIN TIM1_Init 1 */

    /* USER CODE END TIM1_Init 1 */
    htim1.Instance               = TIM1;
    htim1.Init.Prescaler         = 0;
    htim1.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim1.Init.Period            = 65535;
    htim1.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim1.Init.RepetitionCounter = 0;
    htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
    {
        Error_Handler();
    }
    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
    {
        Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode     = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
    {
        Error_Handler();
    }
    /* USER CODE BEGIN TIM1_Init 2 */

    /* USER CODE END TIM1_Init 2 */
}

/**
 * @brief TIM3 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM3_Init(void)
{

    /* USER CODE BEGIN TIM3_Init 0 */

    /* USER CODE END TIM3_Init 0 */

    TIM_MasterConfigTypeDef sMasterConfig = {0};
    TIM_OC_InitTypeDef      sConfigOC     = {0};

    /* USER CODE BEGIN TIM3_Init 1 */

    /* USER CODE END TIM3_Init 1 */
    htim3.Instance               = TIM3;
    htim3.Init.Prescaler         = 0;
    htim3.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim3.Init.Period            = 65535;
    htim3.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
    {
        Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode     = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
    {
        Error_Handler();
    }
    sConfigOC.OCMode     = TIM_OCMODE_PWM1;
    sConfigOC.Pulse      = 0;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
    {
        Error_Handler();
    }
    /* USER CODE BEGIN TIM3_Init 2 */

    /* USER CODE END TIM3_Init 2 */
    HAL_TIM_MspPostInit(&htim3);
}

/**
 * @brief TIM14 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM14_Init(void)
{

    /* USER CODE BEGIN TIM14_Init 0 */

    /* USER CODE END TIM14_Init 0 */

    TIM_OC_InitTypeDef sConfigOC = {0};

    /* USER CODE BEGIN TIM14_Init 1 */

    /* USER CODE END TIM14_Init 1 */
    htim14.Instance               = TIM14;
    htim14.Init.Prescaler         = 0;
    htim14.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim14.Init.Period            = 65535;
    htim14.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim14.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim14) != HAL_OK)
    {
        Error_Handler();
    }
    if (HAL_TIM_PWM_Init(&htim14) != HAL_OK)
    {
        Error_Handler();
    }
    sConfigOC.OCMode     = TIM_OCMODE_PWM1;
    sConfigOC.Pulse      = 0;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    if (HAL_TIM_PWM_ConfigChannel(&htim14, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
    {
        Error_Handler();
    }
    /* USER CODE BEGIN TIM14_Init 2 */

    /* USER CODE END TIM14_Init 2 */
    HAL_TIM_MspPostInit(&htim14);
}

/* TIM16 → 1 second interrupt */

void MX_TIM16_Init(void)
{
    htim16.Instance               = TIM16;
    htim16.Init.Prescaler         = 47999; // 48 MHz / 48000 = 1kHz → 1ms tick
    htim16.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim16.Init.Period            = 999; // 1000 ticks = 1 second
    htim16.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim16.Init.RepetitionCounter = 0;
    htim16.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    if (HAL_TIM_Base_Init(&htim16) != HAL_OK)
    {
        Error_Handler();
    }

    HAL_TIM_Base_Start_IT(&htim16); // Start timer interrupt
}

/**
 * @brief GPIO Initialization Function
 * @param None
 *
 * @retval None
 */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    /* USER CODE BEGIN MX_GPIO_Init_1 */

    /* USER CODE END MX_GPIO_Init_1 */

    /* GPIO Ports Clock Enable */
    __HAL_RCC_GPIOF_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    /*Configure GPIO pin Output Level */
    HAL_GPIO_WritePin(GPIOF, con_pulse_Pin | BUZZER_Pin, GPIO_PIN_RESET);

    /*Configure GPIO pin Output Level */
    HAL_GPIO_WritePin(GPIOA,
                      LCD_D0_Pin | LCD_D1_Pin | LCD_D2_Pin | LCD_D3_Pin | LCD_D4_Pin | LCD_D5_Pin | LCD_D6_Pin |
                          LCD_D7_Pin | LCD_RS_Pin | LCD_EN_Pin | LCD_RW_Pin | LCD_RST_Pin | LCD_CS1_Pin | LCD_CS2_Pin,
                      GPIO_PIN_RESET);

    /*Configure GPIO pins : con_pulse_Pin BUZZER_Pin */
    GPIO_InitStruct.Pin   = con_pulse_Pin | BUZZER_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

    /*Configure GPIO pins : LCD_D0_Pin LCD_D1_Pin LCD_D2_Pin LCD_D3_Pin
                             LCD_D4_Pin LCD_D5_Pin LCD_D6_Pin LCD_D7_Pin
                             LCD_RS_Pin LCD_EN_Pin LCD_RW_Pin LCD_RST_Pin
                             LCD_CS1_Pin LCD_CS2_Pin */
    GPIO_InitStruct.Pin = LCD_D0_Pin | LCD_D1_Pin | LCD_D2_Pin | LCD_D3_Pin | LCD_D4_Pin | LCD_D5_Pin | LCD_D6_Pin |
                          LCD_D7_Pin | LCD_RS_Pin | LCD_EN_Pin | LCD_RW_Pin | LCD_RST_Pin | LCD_CS1_Pin | LCD_CS2_Pin;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /*Configure GPIO pins : Down_key_Pin up_Key_Pin Select_key_Pin Start_Stop_Key_Pin
                             Menu_key_Pin */
    GPIO_InitStruct.Pin  = Down_key_Pin | up_Key_Pin | Select_key_Pin | Start_Stop_Key_Pin | Menu_key_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    /* USER CODE BEGIN MX_GPIO_Init_2 */
    /* USER CODE END MX_GPIO_Init_2 */
}




/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1)
    {
    }
    /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t* file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
