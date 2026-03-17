idf_component_register(SRCS "pot_controlled_pwm.c"
	INCLUDE_DIRS "include"
	REQUIRES pwm_engine adc_dma processing_logic
	PRIV_REQUIRES debug_pins)
