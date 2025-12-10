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
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "st7735.h"
#include "fonts.h"
#include "stdlib.h"
#include "stdio.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
#define Object_h 16 //kich thuoc mac dinh cua object
#define Object_w 16
#define PLAYER_SPEED 3	//toc do player
#define BULLET_SPEED 6  // toc do bay cua dan
#define BULLET_DISTANCE 6 //khoang cach gia 2 vien dan
#define DELAY_ANIMATION 30 //set delay tranh ket nun nhan
#define MAX_BULLETS 5 // so bullet toi da xuat hien tren man, tranh spam
#define BULLET_W 2
#define BULLET_H 6
#define COOLDOWN 300 // 300ms moi duoc ban tiep
#define MAX_ESCAPED 5
uint32_t lastMove = 0;
uint32_t lastFire = 0;
uint32_t score = 0;
uint32_t highScore = 0;
char scoreText[20];
uint8_t enemyEscaped = 0;
uint32_t startTime = 0; //set thoi gian ban dau 
uint32_t difficulty = 1; //set do kho
uint32_t buzzerEndTime = 0;
uint8_t buzzerActive = 0;
//1. Player
typedef struct{
	int x; // di chuyen ngang	
	int y; // di chuyen doc
	int w; // chieu rong player
	int h; // chieu cao player
	int bullet_level; //che do dan, khi ban no item thi nhan duoc
}Player;
//2. Bullet
typedef struct{
	int x; // vi tri dan bay
	int y; // dan bay 
	uint8_t active; //che do
	uint16_t color; //chi 1 mau
}Bullet;
//3. Enemy
typedef struct {
    int x; //vi tri xuat phat
		int y; //vi tri dan bay
    int w;	//kich thuoc dich	
		int h;  
    int speed; //toc do roi
    int hp; //mau
    uint8_t active; // che do, song chet
    int type;   //loai dich    
		uint32_t hitTimer;
} Enemy;
//4. Bonus Gem
typedef struct {
	int x;
	int y;
	int w; 
	int h;
	int speed;
	int hp;
	uint8_t active;
} bonusGem;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;

/* USER CODE BEGIN PV */

// bitmap player
const uint16_t player_bitmap[256] = {
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xCE79, 0xCE79, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xCE79, 0xCE79, 0x07FF, 0x07FF, 0xCE79, 0xCE79, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xCE79, 0xCE79, 0x07FF, 0x07FF, 0xCE79, 0xCE79, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0xCE59, 0xCE79, 0xCE79, 0x07FF, 0x07FF, 0xCE79, 0xCE79, 0xCE59, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0xCE59, 0xF800, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xF800, 0xCE59, 0x0000, 0x0000, 0x0000,
    0x0000, 0xCE59, 0xCE59, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE59, 0xCE59, 0x0000,
    0xCE59, 0xF800, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xF800, 0xCE59, 0x0000,
    0xCE59, 0xCE59, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE59, 0xCE59, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0xCE79, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0xCE59, 0xCE79, 0xF800, 0xCE79, 0xCE79, 0xF800, 0xCE79, 0xCE59, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0xCE59, 0xCE79, 0xCE79, 0xCE59, 0xCE79, 0xCE79, 0xCE59, 0xCE79, 0xCE79, 0xCE59, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0xCE59, 0xCE79, 0xCE79, 0x0000, 0xCE59, 0xCE79, 0xCE79, 0xCE59, 0x0000, 0xCE79, 0xCE79, 0xCE59, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFD20, 0xFD20, 0xFD20, 0xFD20, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFD20, 0xFFE0, 0xFFE0, 0xFD20, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFD20, 0xFD20, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
};
Player player;
//bitmap weak enemy
const uint16_t weak_enemy_bitmap[256] = {
    0x0000, 0x0000, 0xFFE0, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFFE0, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0xF81F, 0x0000, 0x0000, 0x0000, 0x0000, 0xF81F, 0xF81F, 0x0000, 0x0000, 0x0000, 0xF81F, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0xF81F, 0x0000, 0x0000, 0x0000, 0xF81F, 0xF81F, 0xF81F, 0xF81F, 0x0000, 0x0000, 0xF81F, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0xF81F, 0x0000, 0x0000, 0x0000, 0xF81F, 0xF81F, 0xF81F, 0xF81F, 0x0000, 0x0000, 0xF81F, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0xC01F, 0xF81F, 0xF81F, 0xC01F, 0xF81F, 0xF81F, 0xF81F, 0xF81F, 0xC01F, 0xF81F, 0xC01F, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0xC01F, 0xF81F, 0x0000, 0x0000, 0xF81F, 0xF81F, 0xF81F, 0xF81F, 0x0000, 0x0000, 0xC01F, 0x0000, 0x0000, 0x0000,
    0x0000, 0xFFE0, 0xC01F, 0xF81F, 0xF81F, 0xF81F, 0xF81F, 0xF81F, 0xF81F, 0xF81F, 0xF81F, 0xF81F, 0xC01F, 0xFFE0, 0x0000, 0x0000,
    0x0000, 0x0000, 0xC01F, 0xC01F, 0xC01F, 0xC01F, 0xC01F, 0xC01F, 0xC01F, 0xC01F, 0xC01F, 0xC01F, 0xC01F, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0xC01F, 0x0000, 0xC01F, 0x0000, 0xC01F, 0x0000, 0x0000, 0xC01F, 0x0000, 0xC01F, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0xF81F, 0x0000, 0xF81F, 0x0000, 0xF81F, 0x0000, 0x0000, 0xF81F, 0x0000, 0xF81F, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0xC01F, 0x0000, 0xC01F, 0x0000, 0xC01F, 0x0000, 0x0000, 0xC01F, 0x0000, 0xC01F, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
};
Enemy weakEnemy;
// bitmap strong enemy
const uint16_t strong_enemy_bitmap[256] = {
    0x0000, 0x0000, 0x0000, 0x0000, 0x9000, 0x0000, 0x0000, 0x0000, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x9000, 0x0000, 0x0000, 0x0000, 0x9000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x02D5, 0x02D5, 0x02D5, 0x02D5, 0x02D5, 0x02D5, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x02D5, 0x02D5, 0x02D5, 0x02D5, 0x02D5, 0x0417, 0x02D5, 0x02D5, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0x02D5, 0x02D5, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0x02D5, 0x02D5, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x02D5, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x02D5, 0x02D5, 0x02D5, 0x0000, 0x0000, 0xF800, 0xF800, 0x0000, 0x0000, 0x02D5, 0x02D5, 0x02D5, 0x0000, 0x0000, 0x0000,
    0x0000, 0x02D5, 0x0417, 0x02D5, 0x0000, 0x02D5, 0xF800, 0xF800, 0x02D5, 0x0000, 0x02D5, 0x0417, 0x02D5, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x02D5, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x02D5, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x02D5, 0x02D5, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x02D5, 0x02D5, 0x0000, 0x0000, 0x0000,
    0x0000, 0x02D5, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x02D5, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
};
Enemy strongEnemy;
// GEM (strong bullet)
const uint16_t bonusGem_bitmap[256] = {
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0020, 0x0020, 0x0020, 0x0020, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0020, 0x0020, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0020, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0020, 0x07FF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x07FF, 0x07FF, 0x0020, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0020, 0x07FF, 0xFFFF, 0xFFFF, 0xFFFF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0020, 0x07FF, 0xFFFF, 0xFFFF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0020, 0x07FF, 0x07FF, 0xFFFF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0000, 0x0000,
    0x0000, 0x0020, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0000, 0x0000,
    0x0020, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0000,
    0x0020, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0000,
    0x0000, 0x0020, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0000, 0x0000,
    0x0000, 0x0020, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0020, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0020, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0020, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0020, 0x0020, 0x07FF, 0x07FF, 0x07FF, 0x07FF, 0x0020, 0x0020, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0020, 0x0020, 0x0020, 0x0020, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
};
bonusGem Gem; 
//strong enemy hit (weak chi can 1 hit la chet nen khong can)
const uint16_t strong_enemy_hit_bitmap[256] = {
		0x0000, 0x0000, 0x0000, 0x0000, 0xF800, 0x0000, 0x0000, 0x0000, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0xF800, 0x0000, 0x0000, 0x0000, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xFFFF, 0xF800, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xF800, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xF800, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0xF800, 0xF800, 0xF800, 0x0000, 0x0000, 0xFFFF, 0xFFFF, 0x0000, 0x0000, 0xF800, 0xF800, 0xF800, 0x0000, 0x0000, 0x0000,
    0x0000, 0xF800, 0xFFFF, 0xF800, 0x0000, 0xF800, 0xFFFF, 0xFFFF, 0xF800, 0x0000, 0xF800, 0xFFFF, 0xF800, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0xF800, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF800, 0xF800, 0x0000, 0x0000, 0x0000,
    0x0000, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xF800, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000

};
Bullet bullet[MAX_BULLETS];

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void buzzer(uint16_t timeMs){
	HAL_GPIO_WritePin(BEEPER_GPIO_Port, BEEPER_Pin, 1);
	buzzerActive = 1;
	buzzerEndTime = HAL_GetTick() + timeMs;
}
void updateBuzzer(){
	if(buzzerActive && HAL_GetTick() >= buzzerEndTime){
		HAL_GPIO_WritePin(BEEPER_GPIO_Port, BEEPER_Pin, 0);
		buzzerActive = 0;
	}
}
//am thanh khi ban
void beepShoot(){
	buzzer(50);
}
//am thanh khi trung enemy
void beepHit(){
	buzzer(100);
}
//am thanh khi an Gem
void beepGem(){
	buzzer(100);
}
//am thanh khi thua
void beepGameOver(){
	buzzer(300);
}

//check va cham, neu 2 vat the gan nhau ve ca dai va rong => san sang de ve lai
int checkCollision(int x1, int x2, int y1, int y2, int h1, int h2, int w1, int w2){
	//x1, y1, h1, w1 : bullet
	//x2, y2, w2, h2 : enemy
	if(x1 < x2 + w2 && // canh phai cua bullet khong vuot qua canh trai enemy
		 x1 + w1 > x2 && // canh trai bullet khong vuot qua canh phai enemy
		 y1 < y2 + h2 && // canh duoi bullet nho hon canh tren enemy (luon dung)
		 y1 + h1 > y2){	 // canh tren cua bullet lon hon canh duoi enemy	
				return 1;
		 }
		return 0;
}		 
void updatePlayer(uint8_t redraw){
	uint32_t now = HAL_GetTick(); // lay thoi gian bo dem hien tai
	// lay vi tri ban dau 
	int oldX = player.x; 
	int oldY = player.y;
	uint8_t flag = 0; // set flag, tranh ket lam nhap nhay, ve di ve lai hinh
	//neu nhan nut len
	if(now - lastMove >= DELAY_ANIMATION){
	if(HAL_GPIO_ReadPin(BTN_UP_GPIO_Port, BTN_UP_Pin) == 0){
		if(player.y > 0){ // vi toa do ban dau da la dinh nen khong can -
				player.y -= PLAYER_SPEED; // - la di chuyen len tren
				flag = 1;
		}
		if(player.y < 0) player.y = 0;  //set gia tri mac dinh de no khong nhay ra vi speed
	}
	if(HAL_GPIO_ReadPin(BTN_DOWN_GPIO_Port, BTN_DOWN_Pin) == 0){
		if(player.y < 160 - Object_h){ // toa do ban dau la dinh nen phai tru
			player.y += PLAYER_SPEED;
			flag = 1;
		}
		if(player.y > 160 - Object_h)
			player.y = 160 - Object_h; // set gia tri mac dinh de no khong nhay ra vi speed
	}
	if(HAL_GPIO_ReadPin(BTN_LEFT_GPIO_Port, BTN_LEFT_Pin) == 0){
		if(player.x > 0){ // tuong tu y
			player.x -= PLAYER_SPEED;
			flag = 1;
		}
		if(player.x < 0) player.x = 0;
	}
	if(HAL_GPIO_ReadPin(BTN_RIGHT_GPIO_Port, BTN_RIGHT_Pin) == 0){
		if(player.x < 128 - Object_w){ // tuong tu y
			player.x += PLAYER_SPEED;
			flag = 1;}// cap nhat lai tg chi khi co di chuyen
		if(player.x > 128 - Object_w) 
			player.x = 128 - Object_w;
	}
	
		if(flag == 1) lastMove = now;
	}
	 if(flag == 1 || redraw == 1){
        if(flag == 1){ 
            if(player.x != oldX){
                if(player.x > oldX){ 
                    // di chuyen phai thi xoa trai
                    int fillX = oldX;
                    int fillW = player.x - oldX; // chieu rong duoi
                    ST7735_FillRectangle(fillX, oldY, fillW, player.h, ST7735_BLACK);
                } 
                else { 
                    // 
                    int fillX = player.x + player.w;
                    int fillW = oldX - player.x;
                    ST7735_FillRectangle(fillX, oldY, fillW, player.h, ST7735_BLACK);
                }
            }
            if(player.y != oldY){
                if(player.y > oldY){ 
                    // Di chuyen xuong duoi xoa tren
                    int fillY = oldY;
                    int fillH = player.y - oldY;
                    ST7735_FillRectangle(oldX, fillY, player.w, fillH, ST7735_BLACK);
                } 
                else { 
                    // Di chuyen len xoa xuong
                    int fillY = player.y + player.h;
                    int fillH = oldY - player.y;
                    ST7735_FillRectangle(oldX, fillY, player.w, fillH, ST7735_BLACK);
                }
            }
        }
        else if(redraw == 1){
            ST7735_FillRectangle(player.x, player.y, player.w, player.h, ST7735_BLACK); 
        }
				//ve lai player
        ST7735_DrawImage(player.x, player.y, Object_w, Object_h, player_bitmap);	
    }
}
void updateDifficulty(){
	uint32_t timeUpdate = (HAL_GetTick() - startTime) / 1000; // set ve seconds
	uint32_t newDifficulty = 1 + (timeUpdate / 20);
	if(newDifficulty > 5) newDifficulty = 5;
	difficulty = newDifficulty;
}
void updateOneEnemy(Enemy *e, const uint16_t *bitmap, const uint16_t *hitbitmap){
	// neu dich con song
	if(e->active == 1){
		//fill hinh cu
		int actualSpeed = e->speed + (difficulty - 1) / 2; // +0.5 moi lv
		if(actualSpeed > 3) actualSpeed = 3; // gioi han toc do
		if(e->y >= 10){
		ST7735_FillRectangle(e->x, e->y, Object_w, actualSpeed, ST7735_BLACK);
		}
		e->y += actualSpeed;
		// chi ve khi hoan toan o duoi scoreboard
		if(e->y >= 10){
		if(HAL_GetTick() - e->hitTimer < 100){
			ST7735_DrawImage(e->x, e->y, Object_w, Object_h, hitbitmap);
		}
		else{
			ST7735_DrawImage(e->x, e->y, Object_w, Object_h, bitmap);
		}}
		// check thoat khoi man hinh
		if(e->y > 160){
			ST7735_FillRectangle(e->x, e->y - e->speed, Object_w, Object_h, ST7735_BLACK); // reset nen xoa
			e->active = 0;
			e->y = -Object_h; // quay lai dinh, lam cho no tutu xuong, tranh cham bang diem
			enemyEscaped++;
		}}
			//random dich ra(co the loi dung gettick lam random
		else{
			int spawnLv = 30 - (difficulty * 4);
			if(spawnLv <= 7) spawnLv = 7; // setup limit
			if(rand() % spawnLv == 0){
			//kich hoat lai
				e->active = 1;
				e->x = (rand() % (128 - e->w));
				e->y = -Object_h;
			//reset lai hp dich, neu type 1(strong enemy) => hp = 3, else hp = 1(weakenemy)
				e->hp = (e->type == 1) ? 3 : 1; 
		}
	}
}
void updateGem(bonusGem *g, const uint16_t *bitmap){
if(g->active == 1){
		//fill hinh cu
		if(g -> y >= 10){
			ST7735_FillRectangle(g->x, g->y, Object_w, g->speed, ST7735_BLACK);}
		g->y += g->speed; // dich xuong 
			//chi strong enemy moi can hieu ung nay
		if(g->y >= 10){
      ST7735_DrawImage(g->x, g->y, Object_w, Object_h, bitmap);
   }
		// check thoat khoi man hinh
		if(g->y > 180){
			ST7735_FillRectangle(g->x, g->y - g->speed, Object_w, Object_h, ST7735_BLACK); // reset nen xoa
			g->active = 0;
			g->y = 10; // quay lai dinh, lam cho no tutu xuong
			g->y = -Object_h;
		}}
			//random dich ra(co the loi dung gettick lam random
		else{
			if(rand() % 3600 == 0){
			//kich hoat lai
				g->active = 1;
				g->x = (rand() % (128 - g->w));
				g->y = -Object_h;
			}
	}
}
//scoreboard
void scoreBoard(){
	ST7735_FillRectangle(0, 0, 128, 10, ST7735_BLACK);
	char scoreText[30];
	// string diem
	sprintf(scoreText, "Score:%u  Live:%d", score, MAX_ESCAPED - enemyEscaped);
	//hien thi diem
	ST7735_WriteString(2, 2, scoreText, Font_7x10, ST7735_WHITE, ST7735_BLACK);
}
void addScore(uint16_t points){
	score += points;
	//cap nhat highscore
	if(score > highScore){
		highScore = score;
	}
	scoreBoard();
}
void updateAllEnemy(){
	//add enemy
	updateOneEnemy(&weakEnemy, weak_enemy_bitmap,weak_enemy_bitmap);
	updateOneEnemy(&strongEnemy , strong_enemy_bitmap, strong_enemy_hit_bitmap);
}
void fireBullet(){
	uint32_t now = HAL_GetTick();
	//kiem tra Cooldown, neu khong duoc thi chua chay
	if(now - lastFire < COOLDOWN) return;
	if(HAL_GPIO_ReadPin(BTN_FIRE_GPIO_Port, BTN_FIRE_Pin) ==  0){
		for(int i = 0 ; i < MAX_BULLETS; i++){
			if(bullet[i].active == 0){
				bullet[i].active = 1;
				// tinh toan de xuat tu dau may bay
				// de no xuat phat tu dau may bay
				bullet[i].x = player.x + (Object_w / 2) - (BULLET_W / 2);
				bullet[i].y = player.y - BULLET_H; // cho no bay ra tu dau
				//mau dan
				bullet[i].color = ST7735_WHITE;
				lastFire = now;
				beepShoot();
				return;
			}
		}
	}
}
void updateBullet(){
	for(int i = 0; i < MAX_BULLETS; i++){
      if(bullet[i].active){
         int oldY = bullet[i].y;
       //di chuyen len
				 bullet[i].y -= BULLET_SPEED;
			//fill den lai
			//chi bay den duoi scoreboard
				if(oldY >= 10){
          int fillY = oldY;
          int fillH = BULLET_SPEED + 2;
         if(fillY < 10) {
          int overflow = 10 - fillY;
          fillY = 10;
          fillH -= overflow;
          }
         if(fillH > 0){
           ST7735_FillRectangle(bullet[i].x, fillY, BULLET_W, fillH + 4, ST7735_BLACK);
        }
     }
			//kiem tra bay ra khoi man hinh
			if(bullet[i].y + BULLET_H < 10){
          if(oldY >= 10){
          int clearY = oldY;
          int clearH = BULLET_H;
          if(clearH > 0){
             ST7735_FillRectangle(bullet[i].x, clearY, BULLET_W, clearH + 8, ST7735_BLACK);
          }
         }
           bullet[i].active = 0;
      }
			else if(bullet[i].y >= 10){
              ST7735_FillRectangle(bullet[i].x, bullet[i].y, BULLET_W, BULLET_H, bullet[i].color);
      }
			else if(bullet[i].y < 10 && bullet[i].y + BULLET_H > 10) {
           int drawY = 10;
           int drawH = (bullet[i].y + BULLET_H) - 10;
           if(drawH > 0){
               ST7735_FillRectangle(bullet[i].x, drawY, BULLET_W, drawH, bullet[i].color);
            }
			}
     }
    }
   }
	

void checkBulletEnemyCollision(){
	for(int i = 0; i < MAX_BULLETS; i++){
		if(bullet[i].active){
			if(weakEnemy.active && checkCollision(bullet[i].x,weakEnemy.x, bullet[i].y, weakEnemy.y, BULLET_H, Object_h, BULLET_W, Object_w)){
				ST7735_FillRectangle(bullet[i].x, bullet[i].y, BULLET_W, BULLET_H, ST7735_BLACK); // xoa truoc de tranh dinh vet dan
				bullet[i].active = 0;
				weakEnemy.active = 0;
				//khong set enemy.active = 0 vi nhu vay se khong bao gio hien lai
				ST7735_FillRectangle(weakEnemy.x, weakEnemy.y,Object_w, Object_h, ST7735_BLACK);	
				weakEnemy.y = -16;
				weakEnemy.x = rand() % (128 - Object_w);
				weakEnemy.active = 1; // hoi sinh
				addScore(10);
				beepHit();
			}
			if(strongEnemy.active && checkCollision(bullet[i].x,strongEnemy.x, bullet[i].y, strongEnemy.y, BULLET_H, Object_h, BULLET_W, Object_w)){
				ST7735_FillRectangle(bullet[i].x, bullet[i].y, BULLET_W, BULLET_H, ST7735_BLACK); // xoa truoc de do dinh vet dan
				bullet[i].active = 0;
				strongEnemy.hp--;
				strongEnemy.hitTimer = HAL_GetTick(); //trigger hit
				ST7735_FillRectangle(bullet[i].x, bullet[i].y, BULLET_W, BULLET_H, ST7735_BLACK);
				addScore(5);
				beepHit();
				if(strongEnemy.hp == 0){
					strongEnemy.active = 0;
					ST7735_FillRectangle(strongEnemy.x, strongEnemy.y, Object_w, Object_h, ST7735_BLACK);
					strongEnemy.y = -16;
          strongEnemy.x = rand() % (128 - Object_w);
          strongEnemy.hp = 3;
          strongEnemy.active = 1;
					addScore(20);
				}
			}
			if(Gem.active && checkCollision(bullet[i].x,Gem.x, bullet[i].y, Gem.y, BULLET_H, Object_h, BULLET_W, Object_w)){
				ST7735_FillRectangle(bullet[i].x, bullet[i].y, BULLET_W, BULLET_H, ST7735_BLACK); // xoa truoc de tranh dinh vet dan
				bullet[i].active = 0;
				Gem.active = 0;
				//khong set enemy.active = 0 vi nhu vay se khong bao gio hien lai
				ST7735_FillRectangle(Gem.x, Gem.y,Object_w, Object_h, ST7735_BLACK);	
				Gem.y = -16;
				Gem.x = rand() % (128 - Object_w);
				Gem.active = 1; // hoi sinh
				addScore(50);
				beepGem();
			}
		}
	}
}
/* USER CODE END 0 */
/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
 //cho nen den
	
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
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
	ST7735_Init();
	ST7735_FillScreen(ST7735_BLACK);
	//setup starttime
	startTime = HAL_GetTick();
	//reset buzzer
	updateBuzzer();
	//setup score
	scoreBoard();
	//setup player
	player.w = Object_w;
	player.h = Object_h;
	player.x = 56;
	player.y = 134;
	player.bullet_level = 1;
	//print player
	ST7735_DrawImage(player.x, player.y, player.w, player.h, player_bitmap);
	//setup weak_enemy
	weakEnemy.w = Object_w;
	weakEnemy.h = Object_h;
	weakEnemy.active = 1; // dang song
	weakEnemy.x = 20;
	weakEnemy.y = 20;
	weakEnemy.type = 0; //type loai yeu
	weakEnemy.hp = 1;
	weakEnemy.speed = 1;
	//print weak_enemy
	ST7735_DrawImage(weakEnemy.x, weakEnemy.y, weakEnemy.w, weakEnemy.h, weak_enemy_bitmap);
	
		//setup strong_enemy
	strongEnemy.w = Object_w;
	strongEnemy.h = Object_h;
	strongEnemy.active = 1;	// dang song
	strongEnemy.x = 60;
	strongEnemy.y = 60;
	strongEnemy.type = 1; //type loai manh
	strongEnemy.hp = 3; // hp
	strongEnemy.speed = 1;
	//print strong_enemy
	ST7735_DrawImage(strongEnemy.x, strongEnemy.y, strongEnemy.w, strongEnemy.h, strong_enemy_bitmap);
	//setup GEM
	Gem.w = Object_w;
	Gem.h = Object_h;
	Gem.active = 1;
	Gem.speed = 1;
	Gem.x = 90;
	Gem.y = 20;
	Gem.hp = 1;
	ST7735_DrawImage(Gem.x, Gem.y, Gem.w, Gem.h, bonusGem_bitmap);
	//setup bullet
	for(int i = 0; i < MAX_BULLETS; i++){
    bullet[i].active = 0;
    bullet[i].x = 0;
    bullet[i].y = 0;
    bullet[i].color = ST7735_WHITE;
}
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		uint32_t frameBegin = HAL_GetTick();
		updateBuzzer();
		updateDifficulty();
		fireBullet();
		updateBullet();
		checkBulletEnemyCollision();
		updateAllEnemy();
		updateGem(&Gem, bonusGem_bitmap);
		uint8_t redraw = 0;
		if(checkCollision(player.x, weakEnemy.x, player.y, weakEnemy.y, Object_h, Object_h, Object_w, Object_w))
			redraw = 1;
		if(checkCollision(player.x, strongEnemy.x, player.y, strongEnemy.y, Object_h, Object_h, Object_w, Object_w))
			redraw = 1;
		//nhat Gem + 100points
		if(checkCollision(player.x, Gem.x, player.y, Gem.y, Object_h, Object_h,Object_w, Object_w)){
			Gem.active = 0; 
			ST7735_FillRectangle(Gem.x, Gem.y, Object_w, Object_h, ST7735_BLACK);
			Gem.y = -16;
			addScore(100);
			beepGem();
		}
		updatePlayer(redraw);
		//GAMEOVER
		if(enemyEscaped >= MAX_ESCAPED){
			beepGameOver();
			ST7735_FillScreen(ST7735_BLACK);
			ST7735_WriteString(35, 40, "GAME", Font_16x26, ST7735_RED, ST7735_BLACK);
			ST7735_WriteString(35, 65, "OVER", Font_16x26, ST7735_RED, ST7735_BLACK);
			sprintf(scoreText, "Score:%u", score);
			ST7735_WriteString(20, 95, scoreText, Font_7x10, ST7735_WHITE, ST7735_BLACK);
			sprintf(scoreText, "High Score:%u", highScore);
			ST7735_WriteString(20, 110, scoreText, Font_7x10, ST7735_WHITE, ST7735_BLACK);
			HAL_Delay(5000);
			//Reset lv
			startTime = HAL_GetTick();
			difficulty = 1;
			//RESET GAME
			score = 0;
			enemyEscaped = 0;
			//reset player
			player.x = 56; 
			player.y = 134;
			//reset enemy
			weakEnemy.active = 0;
			weakEnemy.y = 10;
			strongEnemy.active = 0;
			strongEnemy.y = 10;
			Gem.active = 0;
			Gem.y = 10;
			ST7735_FillScreen(ST7735_BLACK);
			scoreBoard();
			ST7735_DrawImage(player.x, player.y, Object_w, Object_h, player_bitmap);
		}
		//update sao cho fps co dinh
		uint32_t frameTime = HAL_GetTick() - frameBegin;
		if(frameTime < 60) 
			HAL_Delay(60 - frameTime);

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL16;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, TFT_DC_Pin|TFT_RST_Pin|BEEPER_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : PC13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : TFT_CS_Pin */
  GPIO_InitStruct.Pin = TFT_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(TFT_CS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : TFT_DC_Pin TFT_RST_Pin BEEPER_Pin */
  GPIO_InitStruct.Pin = TFT_DC_Pin|TFT_RST_Pin|BEEPER_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : BTN_UP_Pin BTN_DOWN_Pin BTN_LEFT_Pin BTN_RIGHT_Pin
                           BTN_FIRE_Pin */
  GPIO_InitStruct.Pin = BTN_UP_Pin|BTN_DOWN_Pin|BTN_LEFT_Pin|BTN_RIGHT_Pin
                          |BTN_FIRE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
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
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
