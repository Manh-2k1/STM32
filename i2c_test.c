#include "stm32f10x.h"
#define set(port, bit) port|=(unsigned int)(1<<bit)
#define reset(port, bit) port&=~(unsigned int)(1<<bit)
#define toggle(port, bit) port^=(1<<bit)
static void gpio_init(void)
{
	set(RCC->APB2ENR, 3);
	
	set(RCC->APB2ENR, 2);
	set(GPIOA->CRL, 0);
	set(GPIOB->CRL, 1);
	reset(GPIOA->CRL, 2);
	reset(GPIOA->CRL, 3);
	
	set(GPIOB->CRH, 0);
	set(GPIOB->CRH, 1);
	reset(GPIOB->CRH, 2);
	set(GPIOB->CRH, 3);
	set(GPIOB->CRH, 4);
	set(GPIOB->CRH, 5);
	reset(GPIOB->CRH, 6);
	set(GPIOB->CRH, 7);
	
	set(GPIOB->CRL, 24);
	set(GPIOB->CRL, 25);
	reset(GPIOB->CRL, 26);
	set(GPIOB->CRL, 27);
	set(GPIOB->CRL, 28);
	set(GPIOB->CRL, 29);
	reset(GPIOB->CRL, 30);
	set(GPIOB->CRL, 31);
}
static void i2c_init(void)
{
	set(RCC->APB1ENR, 21);
	
	set(I2C1->CR1, 15);
	reset(I2C1->CR1, 15);
	
	set(I2C1->CR1, 10);
	set(I2C1->CR1, 5);
	reset(I2C1->CR1, 1);
	
	I2C1->OAR1 |= (0x27<<1);
	I2C1->OAR2 |= (0x27<<1);
	reset(I2C1->CCR, 15);
	reset(I2C1->CCR, 14);
	I2C1->CR2 |= 0x50;
	I2C1->CCR |= 0x28;
	I2C1->TRISE |= 0x09;

	set(I2C1->CR1, 0);
}
static void i2c_start(void)
{
	while(I2C1->SR2 & (1<<1));
	set(I2C1->CR1, 8);
	while (!(I2C1->SR1 & I2C_SR1_SB));
}
static void i2c_stop(void)
{
	while (!(I2C1->SR1 & (1 << 2)));
	set(I2C1->CR1, 9);
}
static void i2c_send_byte(char data)
{
	//i2c_start();
	while(!(I2C1->SR1 & (1<<7)));
	I2C1->DR = data;
	while (!(I2C1->SR1 & (1 << 2)));
	while(!(I2C1->SR1 & (1<<7)));
	while(I2C1->SR1 & (1 << 10));
	//i2c_stop();
}
static void i2c_send_string(char *data)
{
	int i = 0;
	for(i = 0; data[i] != '\0'; i++)
	{
		i2c_send_byte(data[i]);
	}
}
static void i2c_send_address(uint8_t addr, uint8_t dir)
{
	if(dir == 0)
	{
		i2c_send_byte((char)(addr<<1));
	}
	else
	{
		i2c_send_byte((char)(addr<<1)|0x01);
	}
	while (!(I2C1->SR1 & (1 << 1)));
}
static void I2C_Delay(volatile uint32_t nCount) {
  while (nCount--);
}
int main(void)
{
	
	char *a = "Dinh Nam Uet";
	uint8_t addr = 0x27;
	gpio_init();
	i2c_init();
	while(1)
	{
		i2c_start();
		set(GPIOA->ODR, 0);
		i2c_send_address(addr, 0);
		i2c_send_byte('a');
		i2c_send_string(a);
		i2c_stop();
		I2C_Delay(1000000);
	}
}
