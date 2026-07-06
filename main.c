/******************************************************************************
* File Name:   main.c
*
* Description: This is the code example for ModusToolbox that demonstrates the
*              generation of random width PWM signals using Pulse width modulation
*              pseudo-random mode (PWM PR) function in TCPWM.
*
* Related Document: See README.md
*
*
*******************************************************************************
* $ Copyright 2026 - YEAR Cypress Semiconductor $
*******************************************************************************/

#include "cy_gpio.h"
#include "cybsp.h"

/*******************************************************************************
* Macros
********************************************************************************/


/*******************************************************************************
* Function Prototypes
********************************************************************************/


/*******************************************************************************
* Global Variables
********************************************************************************/


/*******************************************************************************
* Function Name: main
********************************************************************************
* Summary:
* Application entry point. Initializes the device, configures the TCPWM block
* in pseudo-random mode, and starts the counter.
*
* Return: int
*
*******************************************************************************/
int main(void)
{
    cy_rslt_t result;

    /* Initialize the device and board peripherals */
    result = cybsp_init();
    
    /* Board init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    /* Enable global interrupts */
    __enable_irq();

    /* TCPWM Mode initial */
    if (CY_TCPWM_SUCCESS != Cy_TCPWM_PWM_Init(TCPWM_PR_HW, TCPWM_PR_NUM, &TCPWM_PR_config))
    {
        CY_ASSERT(0);
    }

    /* Enable the initialized PWM */
    Cy_TCPWM_PWM_Enable(TCPWM_PR_HW, TCPWM_PR_NUM);

    /* Set a non-zero seed for the LFSR (pseudo-random counter cannot advance from 0) */
    Cy_TCPWM_Counter_SetCounter(TCPWM_PR_HW, TCPWM_PR_NUM, 1UL);

    /* Then start the PWM */
    Cy_TCPWM_TriggerStart_Single(TCPWM_PR_HW, TCPWM_PR_NUM);

    for (;;)
    {
    }
}


/* [] END OF FILE */
