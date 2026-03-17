idf_component_register(SRCS "pwm_engine.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_driver_ledc pwm_engine)