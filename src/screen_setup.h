#define ST7789_DRIVER     // Configure all registers

#define TFT_WIDTH  240
#define TFT_HEIGHT 240

#define TFT_CS   38
#define TFT_MOSI 39
#define TFT_SCLK 40
#define TFT_MISO 41

#define TFT_RST  37
#define TFT_DC   17
#define TFT_BL 18

#define TFT_RGB_ORDER TFT_RGB

#define TFT_BACKLIGHT_ON 1

//#define LOAD_GLCD
//#define LOAD_FONT2
//#define LOAD_FONT4
//#define LOAD_FONT6
//#define LOAD_FONT7
//#define LOAD_FONT8
//#define LOAD_GFXFF

//#define SMOOTH_FONT

#define SPI_FREQUENCY   40000000
#define SPI_READ_FREQUENCY 20000000

#define USE_HSPI_PORT