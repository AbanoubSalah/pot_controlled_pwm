idf_component_register(SRCS "adc_dma.c"
	INCLUDE_DIRS "include"
	REQUIRES esp_adc log
	PRIV_REQUIRES debug_pins)
