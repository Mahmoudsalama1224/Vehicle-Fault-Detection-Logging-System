																									#ifndef COMMON_MACROS_H_
#define COMMON_MACROS_H_

#define SET_BIT(REG, BIT) ((REG) |= (1U << (BIT)))
#define CLEAR_BIT(REG, BIT) ((REG) &= ~(1U << (BIT)))
#define TOGGLE_BIT(REG, BIT) ((REG) ^= (1U << (BIT)))
#define BIT_IS_SET(REG, BIT) (((REG) & (1U << (BIT))) != 0U)
#define BIT_IS_CLEAR(REG, BIT) (((REG) & (1U << (BIT))) == 0U)

#endif
