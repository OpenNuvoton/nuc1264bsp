set(DRV_SRC
adc.c
bpwm.c
clk.c
crc.c
fmc.c
gpio.c
i2c.c
i3c.c
i3cs.c
llsi.c
pdma.c
retarget.c
spi.c
sys.c
timer.c
uart.c
wdt.c
wwdt.c
)


add_library(standard_driver ${DRV_SRC})
