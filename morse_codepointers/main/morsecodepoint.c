#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include <stdbool.h>

#define LED_PIN GPIO_NUM_2
char stringToFlash[32];

volatile uint32_t *gpio_w1ts = (volatile uint32_t*)(0x3FF44008);
volatile uint32_t *gpio_w1tc = (volatile uint32_t*)(0x3FF4400C);

void toMorse(const char *string);
void flashMorse(char morseCodes[][5], int lengthOfMessage);
void flashDash(void);
void flashDot(void);
void waitSpace(void);
const char* getString(void);

//for flashDash() and flashDot(), assume the led is off, and turn it back off before the method finishes
//also assume that the last call had the led pause for 1 time unit after the letter was flashed
//dots last 1 time unit, dashes last 3, the gap inbetween both is 1 time unit
//dot -> 'o', dash -> 'a'

const char* morseConvert(char letter){
    const char* const MORSE[26] = {"oa", "aooo", "aoao", "aoo", "o", "ooao", "aao", "oooo", "oo", "oaaa", "aoa",
    "oaoo", "aa", "ao", "aaa", "oaao", "aaoa", "oao", "ooo", "a", "ooa", "oooa", "oaa", "aooa", "aoaa", "aaoo"};
    
    if(letter == ' '){
        return "s";
    }
    return MORSE[letter - 65];
}


void toMorse(const char *string){

    int lengthOfString = strlen(string);
    char tempString[lengthOfString];
    char output[lengthOfString][5];//length of string and max num of chars for morse is 4

    for(int i=0; i< (lengthOfString); i++){
        tempString[i] = toupper(string[i]);
    }

    for(int i=0; i <(lengthOfString); i++){
        char readChar = tempString[i];
        const char *charCode = morseConvert(readChar);
        int j=0;
        for(j=0; j<4; j++){
            if(charCode[j] == '\0'){
                break;
            }
            else{
                output[i][j] = charCode[j];
            }
        }
        output[i][j] = '\0';
    }

    flashMorse(output, lengthOfString);
}

void flashMorse(char morseCodes[][5], int lengthOfMessage){
    
    for(int i=0; i <(lengthOfMessage); i++){
        for(int j=0; j<4; j++){
            if(morseCodes[i][j] == 'o'){
                flashDot();
            }
            else if(morseCodes[i][j] == 'a'){
                flashDash();
            }
            else if(morseCodes[i][j] == 's'){
                waitSpace();
            }
        }
    }
}

void waitSpace(void){
    vTaskDelay(pdMS_TO_TICKS(300));
}

void flashDash(void){

    *gpio_w1ts = (1 << 2);
    vTaskDelay(pdMS_TO_TICKS(900));
    *gpio_w1tc = (1 << 2);
    vTaskDelay(pdMS_TO_TICKS(300));

}

void flashDot(void){
    *gpio_w1ts = (1 << 2);
    vTaskDelay(pdMS_TO_TICKS(300));
    *gpio_w1tc = (1 << 2);
    vTaskDelay(pdMS_TO_TICKS(300));
}

const char* getString(){
    bool reading = true;

    printf("\nString to flash\n");
    fflush(stdout);
    while(reading){
        int i =0;
        for(i=0; i<31;){
            int c = getchar();
            
            if(c != EOF){
                if(c == '\n' || c == '\r'){
                    if(i==0){
                        continue;
                    }
                    break;
                }
                vTaskDelay(pdMS_TO_TICKS(20));
                stringToFlash[i] = (char)c;
                putchar(c);
                fflush(stdout);
                i++;
            }
            else{
                vTaskDelay(pdMS_TO_TICKS(20));

            }     
        }
        stringToFlash[i] = '\0';
        reading = false;
    }
    return stringToFlash;
}


void app_main(void){

    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_PIN, 0);

    
    
    bool checking = true;
    do{

        toMorse(getString());
        printf("\nAnother string?\n");
        int c;
        
        do{
            c = getchar();
            vTaskDelay(pdMS_TO_TICKS(20));
        } while(c == EOF || c == '\r' || c == '\n');
        
        putchar(c);
        printf("\n");
        fflush(stdout);
        
        if(c == 'Y' || c == 'y'){
            vTaskDelay(pdMS_TO_TICKS(20));
            toMorse(getString());
        }
        else if(c == 'N' || c == 'n'){
            vTaskDelay(pdMS_TO_TICKS(20));
            checking = false;
        }
    }while(checking);


}
