#include <stdint.h>

int main(void)
{
        uint32_t RCC = (0x40023800);
        uint32_t AHB1ENR = (0x30);
        uint32_t RCC_AHB1ENR = RCC + AHB1ENR;

        uint32_t GPIOA = (0x40020000);

        uint32_t MODER = (0x00);
        uint32_t GPIO_MODER = GPIOA + MODER;
        uint32_t GPIO_MODER_5 = GPIO_MODER + (0x10);

        uint32_t ODR = (0x14);
        uint32_t GPIO_ODR = GPIOA + ODR;
        uint32_t GPIO_ODR_5 = GPIO_ODR + (0x05);

        // Enable Clock GPIOA         (RCC->AHB1ENR)
        RCC_AHB1ENR = RCC_AHB1ENR | (0x01);
        // PA5 Output                        (GPIOA->MODER)
        GPIO_MODER_5 = GPIO_MODER_5 | (0x01);

        while(1){
                for(uint32_t i = 0 ; i<100000; i++);
                // Toggle PA5                (GPIOA->ODR)
                GPIO_ODR_5 = ~(GPIO_ODR_5);
        }
}
