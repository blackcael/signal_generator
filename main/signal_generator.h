#ifndef SIGNAL_GENERATOR_H
#define SIGNAL_GENERATOR_H 

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>


#define SIGNAL_GENERATOR_DEF_FREQ 400

 void signal_generator_init(int);

 void signal_generatorset_duty_cycle(int channel, uint32_t duty_cycle);


#endif //SIGNAL_GENERATOR_H