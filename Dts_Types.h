/**
 * \author Mr.Nobody
 * \file Dts_Types.h
 * \ingroup Dts
 * \brief Dts module global types definition
 *
 * This file contains the types definitions used across the module and are
 * available for other modules through the Port file.
 *
 * The digital temperature sensor has no GPIO pin (RM0468 chapter 30, RM0455 / RM0477 chapter 28
 * "Digital temperature sensor (DTS)": the block diagram has no pin-level input/output, only the
 * internal dts_lse / dts_pclk / dts_it / dts_wkup signals and the four hardware trigger sources,
 * which are themselves internal peripheral events, not pins) - no pin table is generated for this
 * module (checked against the README pin naming convention before writing any type below).
 *
 * The DTS exists on STM32H72x / H73x, STM32H7A3 / H7B0 / H7B3 and every STM32H7R / STM32H7S line;
 * STM32H742 / H743 / H745 / H747 / H750 / H753 / H755 / H757 have none (no CMSIS definition DTS),
 * every function of the module then returns \ref DTS_REQUEST_ERROR.
 *
 */

/**
 * \defgroup Dts Dts
 * \brief Dts module
 */

#ifndef DTS_DTS_TYPES_H
#define DTS_DTS_TYPES_H
/* ============================== INCLUDES ================================== */
#include "stdint.h"                         /* Module types definition        */
#include "Stm32.h"                          /* STM32H7RS family (trigger list) */
/* ========================== SYMBOLIC CONSTANTS ============================ */

/** Null pointer definition */
#define DTS_NULL_PTR                          ( ( void* ) 0u )

/* ========================== EXPORTED MACROS =============================== */

/* ============================== TYPEDEFS ================================== */

/** \brief Type signaling major version of SW module */
typedef uint8_t dts_MajorVersion_t;

/** \brief Type signaling minor version of SW module */
typedef uint8_t dts_MinorVersion_t;

/** \brief Type signaling patch version of SW module */
typedef uint8_t dts_PatchVersion_t;

/** \brief Type signaling actual version of SW module */
typedef struct
{
    dts_MajorVersion_t Major; /**< Major version */
    dts_MinorVersion_t Minor; /**< Minor version */
    dts_PatchVersion_t Patch; /**< Patch version */
}   dts_ModuleVersion_t;


/** Enumeration used to signal request processing state */
typedef enum
{
    DTS_REQUEST_ERROR = 0u, /**< Processing request failed  */
    DTS_REQUEST_OK          /**< Processing request succeed */
}   dts_RequestState_t;


/** Function status enumeration */
typedef enum
{
    DTS_FUNCTION_INACTIVE = 0u, /**< Function status is inactive */
    DTS_FUNCTION_ACTIVE         /**< Function status is active   */
}   dts_FunctionState_t;


/** Flag states enumeration */
typedef enum
{
    DTS_FLAG_INACTIVE = 0u, /**< Inactive flag state */
    DTS_FLAG_ACTIVE         /**< Active flag state   */
}   dts_FlagState_t;


/** \brief Interrupt priority type definition */
typedef uint32_t dts_IrqPrio_t;


/** \brief Reference clock of the frequency measurement (RM0468 30.3.4 / RM0455 / RM0477 28.3.4
 *  "Operating modes", DTS_CFGR1.REFCLK_SEL). */
typedef enum
{
    DTS_CLK_SRC_PCLK = 0u, /**< PCLK: fast and accurate measurement while PCLK runs  */
    DTS_CLK_SRC_LSE,       /**< LSE: works in the low-power modes (LSE must be ready) */
    DTS_CLK_SRC_CNT        /**< Count of available reference clock sources           */
}   dts_ClkSource_t;


/** \brief Sampling time, in reference clock cycles (DTS_CFGR1.TS1_SMP_TIME, RM0468 Table 256 /
 *  RM0455 / RM0477 Table "Sampling time configuration"; the raw value 0000 is a duplicate of 0001
 *  (1 cycle) and is not given its own item). */
typedef enum
{
    DTS_SAMPLING_TIME_1 = 1u, /**< 1 reference clock cycle                                          */
    DTS_SAMPLING_TIME_2,      /**< 2 reference clock cycles                                         */
    DTS_SAMPLING_TIME_3,      /**< 3 reference clock cycles                                         */
    DTS_SAMPLING_TIME_4,      /**< 4 reference clock cycles                                         */
    DTS_SAMPLING_TIME_5,      /**< 5 reference clock cycles                                         */
    DTS_SAMPLING_TIME_6,      /**< 6 reference clock cycles                                         */
    DTS_SAMPLING_TIME_7,      /**< 7 reference clock cycles                                         */
    DTS_SAMPLING_TIME_8,      /**< 8 reference clock cycles                                         */
    DTS_SAMPLING_TIME_9,      /**< 9 reference clock cycles                                         */
    DTS_SAMPLING_TIME_10,     /**< 10 reference clock cycles                                        */
    DTS_SAMPLING_TIME_11,     /**< 11 reference clock cycles                                        */
    DTS_SAMPLING_TIME_12,     /**< 12 reference clock cycles                                        */
    DTS_SAMPLING_TIME_13,     /**< 13 reference clock cycles                                        */
    DTS_SAMPLING_TIME_14,     /**< 14 reference clock cycles                                        */
    DTS_SAMPLING_TIME_15,     /**< 15 reference clock cycles                                        */
    DTS_SAMPLING_TIME_CNT     /**< Count of available sampling time settings (16: 0 unused + 1..15) */
}   dts_SamplingTime_t;


/**
 * \brief Measurement trigger source (DTS_CFGR1.TS1_INTRIG_SEL, RM0468 Table 257 / RM0455 Table 215
 *        "Trigger configuration": lptim1_out, lptim2_out, lptim3_out, exti13 on STM32H7; RM0477
 *        Table 247: lptim4_out, lptim2_ch1, lptim3_ch1, exti13 on STM32H7R / STM32H7S - LPTIM1 is
 *        no trigger there, LPTIM4 takes its code). Every line with the DTS has LPTIM3; STM32H7 has
 *        no PLAY1.
 */
typedef enum
{
    DTS_TRIGGER_SOFTWARE = 0u, /**< No hardware trigger, \ref Dts_Set_MeasurementStart only          */
#if !defined(STM32H7RS)
    DTS_TRIGGER_LPTIM1,        /**< LPTIM1 output (lptim1_out, STM32H7 only)                          */
#endif
    DTS_TRIGGER_LPTIM2,        /**< LPTIM2 output (lptim2_out; channel 1, lptim2_ch1, on STM32H7R / S) */
    DTS_TRIGGER_LPTIM3,        /**< LPTIM3 output (lptim3_out; channel 1, lptim3_ch1, on STM32H7R / S) */
#if defined(STM32H7RS)
    DTS_TRIGGER_LPTIM4,        /**< LPTIM4 output (lptim4_out, STM32H7R / STM32H7S only)              */
#endif
    DTS_TRIGGER_EXTI13,        /**< EXTI line 13 rising edge                                         */
    DTS_TRIGGER_CNT            /**< Count of available trigger sources                               */
}   dts_Trigger_t;


/** \brief Direction of a threshold crossing reported by \ref dts_ThresholdCallback_t. */
typedef enum
{
    DTS_THRESHOLD_LOW = 0u, /**< The temperature reached or went below the low threshold  */
    DTS_THRESHOLD_HIGH      /**< The temperature reached or went above the high threshold */
}   dts_ThresholdDirection_t;


/** \brief Measurement state machine (DTS_SR.TS1_RDY plus the module's own request bookkeeping,
 *  matches the README \ref dts_State_t table). */
typedef enum
{
    DTS_STATE_DISABLED = 0u, /**< \ref Dts_Init not called (yet) or \ref Dts_Deinit called              */
    DTS_STATE_STARTING,      /**< Sensor enabled, waiting for TS1_RDY (settling time)                   */
    DTS_STATE_IDLE,          /**< Sensor ready, no measurement running                                  */
    DTS_STATE_MEASURING,     /**< A measurement (calibration + frequency count) is running              */
    DTS_STATE_READY,         /**< The last measurement result is available until Dts_Get_Temperature() */
    DTS_STATE_CNT            /**< Count of available states                                             */
}   dts_State_t;


/** \brief Temperature in milli-degrees Celsius (signed, e.g. 41250 = 41.25 degC). */
typedef int32_t dts_Temperature_mC_t;


/** \brief Temperature in whole degrees Celsius (unsigned, calibration reference temperature). */
typedef uint16_t dts_Temperature_degC_t;


/** \brief Periodic measurement period in milliseconds, as requested through
 *  \ref Dts_Set_PeriodicActive (see its Doxygen for the honored resolution). */
typedef uint32_t dts_Period_ms_t;


/** \brief Measurement-complete callback, called with the converted temperature. */
typedef void ( dts_MeasurementCallback_t )( dts_Temperature_mC_t temperature );


/** \brief Threshold-crossing callback, called with the direction of the crossing. */
typedef void ( dts_ThresholdCallback_t )( dts_ThresholdDirection_t direction );


/** \brief Full module configuration used by \ref Dts_Init. */
typedef struct
{
    dts_ClkSource_t            ClkSrc;              /**< Reference clock of the measurement        */
    dts_SamplingTime_t         SamplingTime;        /**< Sampling time of the measurement          */
    dts_Trigger_t              Trigger;             /**< Measurement start trigger                 */
    dts_Temperature_mC_t       LowThreshold;        /**< Low temperature threshold, milli-degrees  */
    dts_Temperature_mC_t       HighThreshold;       /**< High temperature threshold, milli-degrees */
    dts_MeasurementCallback_t *MeasurementCallback; /**< \ref DTS_NULL_PTR disables the callback   */
    dts_ThresholdCallback_t   *ThresholdCallback;   /**< \ref DTS_NULL_PTR disables the callback   */
    dts_IrqPrio_t              IrqPriority;         /**< DTS interrupt priority (0 - highest)      */
}   dts_Config_t;

/* ========================== EXPORTED VARIABLES ============================ */

/* ========================= EXPORTED FUNCTIONS ============================= */


#endif /* DTS_DTS_TYPES_H */
