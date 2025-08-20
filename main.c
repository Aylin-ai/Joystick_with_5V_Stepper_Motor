#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>

// Таблица для полного шага (4 шага)
uint8_t step_table[4] = {
    (1 << PD2), // IN1
    (1 << PD3), // IN2
    (1 << PD4), // IN3
    (1 << PD5)  // IN4
};

void step_motor(int steps) {
    int8_t dir = (steps > 0) ? 1 : -1;   // направление
    steps = (steps > 0) ? steps : -steps;

    static int8_t pos = 0; // текущая позиция в таблице

    for (int i = 0; i < steps; i++) {
        pos += dir;
        if (pos > 3) 
            pos = 0;
        else if (pos < 0) 
            pos = 3;

        PORTD &= ~((1 << PD2) | (1 << PD3) | (1 << PD4) | (1 << PD5));

        // Включаем нужную катушку
        PORTD |= step_table[pos];

        _delay_ms(3);
    }
}

void setup_adc()
{    
    ADMUX |= (1 << REFS0);
    ADCSRA |= (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

uint16_t adc_read(uint8_t port)
{
    ADMUX = (ADMUX & 0xF0) | (port & 0x0F);

    ADCSRA |= (1 << ADSC); // Начать преобразование

    while (ADCSRA & (1 << ADSC)); // После завершения ADSC возвращается в 0, мы ждем этого

    return ADC; // Возвращаем результат
}


int main(void) 
{
    DDRD |= (1 << PD2) | (1 << PD3) | (1 << PD4) | (1 << PD5);
    DDRB &= ~(1 << PB0);

    setup_adc();

    int x, y, z;
    int center_x = adc_read(0);   // калибровка центра
    int center_y = adc_read(1);

    while (1) 
    {
        x = adc_read(0);
        y = adc_read(1);
        z = PINB & (1 << PB0);

        int deviation = x - center_x;

        if (deviation > 50)
            step_motor(1);
        else if (deviation < -50)
            step_motor(-1);

        _delay_ms(5);
    }
}

