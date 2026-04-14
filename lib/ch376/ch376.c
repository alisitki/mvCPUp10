#include "ch376.h"

bool DEBUG_CH376 = 0;
bool INFO_CH376 = 0;

static const char *TAG_usb = "usb";
static const int RX_BUF_SIZE = 1024;

char info_bytes[50];
int gelen_bytes;
int mesaj_length = 0;
int vakit_length = 0;
char file_size_bytes[4];
char gelen;

char uart_data[1048];
char send_data[20];
char vakit_bytes[10000];
char mesaj_bytes[10500];

// void delay_ms(uint16_t gelen){vTaskDelay(gelen / portTICK_PERIOD_MS);}
esp_vfs_spiffs_conf_t conf = {
    .base_path = "/spiffs",
    .partition_label = NULL,
    .max_files = 5,
    .format_if_mount_failed = true};

bool SPIFFS_writex(char *file_name, char *mesaj)
{

    ESP_LOGI("SPIFFS", "Opening file");
    FILE *f = fopen(file_name, "w");
    if (f == NULL)
    {
        ESP_LOGE("SPIFFS", "Failed to open file for writing");
        return 0;
    }
    fprintf(f, "%s", mesaj);
    fclose(f);
    ESP_LOGI("SPIFFS", "File written");
    return 1;
}

void SPIFFS_deinit()
{
    esp_vfs_spiffs_unregister(conf.partition_label);
}

bool SPIFFS_init()
{
    esp_err_t ret = esp_vfs_spiffs_register(&conf);

    ESP_LOGI("SPIFFS", "Initializing SPIFFS");

    if (ret != ESP_OK)
    {
        if (ret == ESP_FAIL)
        {
            ESP_LOGE("SPIFFS", "Failed to mount or format filesystem");
        }
        else if (ret == ESP_ERR_NOT_FOUND)
        {
            ESP_LOGE("SPIFFS", "Failed to find SPIFFS partition");
        }
        else
        {
            ESP_LOGE("SPIFFS", "Failed to initialize SPIFFS (%s)", esp_err_to_name(ret));
        }
        return 0;
    }
    ESP_LOGI("SPIFFS", "Performing SPIFFS_check().");
    ret = esp_spiffs_check(conf.partition_label);
    if (ret != ESP_OK)
    {
        ESP_LOGE("SPIFFS", "SPIFFS_check() failed (%s)", esp_err_to_name(ret));
        return 0;
    }
    else
    {
        ESP_LOGI("SPIFFS", "SPIFFS_check() successful");
    }

    size_t total = 0, used = 0;
    ret = esp_spiffs_info(conf.partition_label, &total, &used);
    if (ret != ESP_OK)
    {
        ESP_LOGE("SPIFFS", "Failed to get SPIFFS partition information (%s). Formatting...", esp_err_to_name(ret));
        esp_spiffs_format(conf.partition_label);
        return 0;
    }
    else
    {
        ESP_LOGI("SPIFFS", "Partition size: total: %d, used: %d", total, used);
    }
    if (used > total)
    {
        ESP_LOGW("SPIFFS", "Number of used bytes cannot be larger than total. Performing SPIFFS_check().");
        ret = esp_spiffs_check(conf.partition_label);
        // Could be also used to mend broken files, to clean unreferenced pages, etc.
        // More info at https://github.com/pellepl/spiffs/wiki/FAQ#powerlosses-contd-when-should-i-run-spiffs_check
        if (ret != ESP_OK)
        {
            ESP_LOGE("SPIFFS", "SPIFFS_check() failed (%s)", esp_err_to_name(ret));
            return 0;
        }
        else
        {
            ESP_LOGI("SPIFFS", "SPIFFS_check() successful");
        }
    }
    return 1;
}

void uart_init(void)
{
    const uart_config_t uart_config = {
        .baud_rate = 9600,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_REF_TICK,
    };
    uart_driver_install(UART_NUM_1, RX_BUF_SIZE * 2, 0, 0, NULL, 0);
    uart_param_config(UART_NUM_1, &uart_config);
    uart_param_config(UART_NUM_2, &uart_config);
    uart_set_pin(UART_NUM_1, TXD_PIN, RXD_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    send_data[0] = SYNC1;
    send_data[1] = SYNC2;
}

//------------------------------------------------------------------
void ch376_write_multi(int len)
{

    uart_write_bytes(UART_NUM_1, &send_data, len + 2);
    vTaskDelay(10 / portTICK_PERIOD_MS);
}
//------------------------------------------------------------------
char ch376_read()
{
    gelen_bytes = 0;
    uart_data[0] = 0;
    vTaskDelay(10 / portTICK_PERIOD_MS);
    gelen_bytes = uart_read_bytes(UART_NUM_1, &uart_data, RX_BUF_SIZE, 10 / portTICK_PERIOD_MS);
    if (gelen_bytes > 0)
    {
        return uart_data[0];
    }
    else
    {
        return 0;
    }
}
//------------------------------------------------------------------
bool ch376_check()
{
    send_data[2] = CMD_CHECK_EXIST;
    send_data[3] = CMD_CHECK_DATA;
    ch376_write_multi(2);
    return (ch376_read() == CMD_CHECK_DATA_NOT);
}

//------------------------------------------------------------------
bool open_file()
{
    send_data[2] = CMD_FILE_OPEN;
    ch376_write_multi(1);
    vTaskDelay(500 / portTICK_PERIOD_MS);
    return (ch376_read() == RET_SUCCESS);
}
//------------------------------------------------------------------
bool disk_con()
{
    send_data[2] = CHECK_DISK_CONNECTION;
    ch376_write_multi(1);
    return (ch376_read() == RET_SUCCESS);
}
//------------------------------------------------------------------
bool disk_mount()
{
    send_data[2] = CHECK_DISK_MOUNT;
    ch376_write_multi(1);
    vTaskDelay(500 / portTICK_PERIOD_MS);
    return (ch376_read() == RET_SUCCESS);
}
//------------------------------------------------------------------
void set_file_name_vakit()
{
    send_data[2] = CMD_SET_FILE_NAME; // /
    send_data[3] = CMD_SET_FILE_NAME; // /
    send_data[4] = 0x56;              // V
    send_data[5] = 0x41;              // A
    send_data[6] = 0x4B;              // K
    send_data[7] = 0x49;              // I
    send_data[8] = 0x54;              // T
    send_data[9] = 0x2E;              // .
    send_data[10] = 0x4D;             // M
    send_data[11] = 0x53;             // S
    send_data[12] = 0x4A;             // J
    send_data[13] = 0x00;             // <00>
    ch376_write_multi(12);
    vTaskDelay(500 / portTICK_PERIOD_MS);
}
//------------------------------------------------------------------
void set_file_name_mesaj()
{
    send_data[2] = CMD_SET_FILE_NAME; // /
    send_data[3] = CMD_SET_FILE_NAME; // /
    send_data[4] = 0x4D;              // M
    send_data[5] = 0x45;              // E
    send_data[6] = 0x53;              // S
    send_data[7] = 0x41;              // A
    send_data[8] = 0x4A;              // J
    send_data[9] = 0x2E;              // .
    send_data[10] = 0x4D;             // M
    send_data[11] = 0x53;             // S
    send_data[12] = 0x4A;             // J
    send_data[13] = 0x00;             // <00>
    ch376_write_multi(12);
    vTaskDelay(500 / portTICK_PERIOD_MS);
}
//------------------------------------------------------------------
bool ch376_host_init()
{
    send_data[2] = CMD_SET_USB_MODE;
    send_data[3] = USB_MODE_HOST;
    ch376_write_multi(2);
    send_data[2] = CMD_SET_USB_MODE;
    send_data[3] = USB_MODE_HOST_RESET;
    ch376_write_multi(2);
    send_data[2] = CMD_SET_USB_MODE;
    send_data[3] = USB_MODE_HOST;
    ch376_write_multi(2);
    ch376_read();
    send_data[2] = CMD_GET_STATUS;
    ch376_write_multi(1);
    return (ch376_read() == USB_INT_CONNECT);
}
//------------------------------------------------------------------
bool ch376_setup()
{

    if (ch376_host_init())
    {
        if (INFO_CH376)
            ESP_LOGI(TAG_usb, "Ch376 USB HOST READY !\n");
    }
    else
    {
        if (DEBUG_CH376)
            ESP_LOGI(TAG_usb, "Ch376 USB HOST FAILED ! \n");
        return false;
    }

    return true;
}
//------------------------------------------------------------------
void close_file()
{
    send_data[2] = CMD_FILE_CLOSE;
    send_data[3] = 0x00;
    ch376_write_multi(2);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
}
//------------------------------------------------------------------
bool check_disk()
{

    if (disk_con())
    {

        if (INFO_CH376)
            ESP_LOGI(TAG_usb, "USB DISK CONNECTION OK !\n");

        if (disk_mount())
        {
            if (INFO_CH376)
                ESP_LOGI(TAG_usb, "USB DISK INITIALIZATION OK !\n");
            return 1;
        }
        else
        {
            if (DEBUG_CH376)
                ESP_LOGI(TAG_usb, "USB DISK INITIALIZATION FAIL !\n");
        }
    }
    else
    {
        if (DEBUG_CH376)
            ESP_LOGI(TAG_usb, "USB DISK CONNECTION FAIL !\n");
    }

    return 0;
}
//------------------------------------------------------------------
void get_file_size()
{

    send_data[2] = CMD_GET_FILE_SIZE;
    send_data[3] = FILE_SIZE_CONST;
    ch376_write_multi(2);
    vTaskDelay(50 / portTICK_PERIOD_MS);

    ch376_read();

    file_size_bytes[0] = uart_data[0];
    file_size_bytes[1] = uart_data[1];
    file_size_bytes[2] = uart_data[2];
    file_size_bytes[3] = uart_data[3];
}

//------------------------------------------------------------------
char ready_go()
{

    send_data[2] = CMD_BYTE_RD_GO;
    ch376_write_multi(1);
    vTaskDelay(50 / portTICK_PERIOD_MS);
    gelen = ch376_read();
    return (gelen != 0);
}
//------------------------------------------------------------------
bool read_multi_bytes()
{
    send_data[2] = CMD_RD_USB_DATA0;
    ch376_write_multi(1);
    vTaskDelay(250 / portTICK_PERIOD_MS);
    return (ch376_read() != 0);
}
//------------------------------------------------------------------
bool check_ready_to_read_multi_bytes(char size_low, char size_high)
{
    vTaskDelay(100 / portTICK_PERIOD_MS);
    send_data[2] = CMD_BYTE_READ;
    send_data[3] = size_low;
    send_data[4] = size_high;
    ch376_write_multi(3);
    vTaskDelay(10 / portTICK_PERIOD_MS);

    return (ch376_read() == READY_TO_READ);
}
//------------------------------------------------------------------
char *get_mesaj()
{

    int file_size = 0;
    int size_counter = 0;
    // char is_ready = 0;

    set_file_name_mesaj();
    vTaskDelay(50 / portTICK_PERIOD_MS);

    if (open_file())
    {
        vTaskDelay(50 / portTICK_PERIOD_MS);

        get_file_size();
        vTaskDelay(50 / portTICK_PERIOD_MS);

        file_size = (file_size_bytes[1] << 8) + file_size_bytes[0];

        mesaj_length = file_size;

        char *mesajlar = malloc(file_size + 1);

        if (INFO_CH376)
            ESP_LOGI(TAG_usb, "file size !%d \n", file_size);

        // vTaskDelay(50 / portTICK_PERIOD_MS);

        if (check_ready_to_read_multi_bytes(file_size_bytes[0], file_size_bytes[1]))
        {

            vTaskDelay(100 / portTICK_PERIOD_MS);

            while (uart_data[0] != 0)
            {

                if (read_multi_bytes())
                {
                    // vTaskDelay(50 / portTICK_PERIOD_MS);

                    for (int q = 0; q < uart_data[0]; q++)
                    {
                        mesaj_bytes[size_counter + q] = uart_data[q + 1];
                    }

                    size_counter = size_counter + uart_data[0];

                    // is_ready = ready_go();

                    // delay(250);

                    if (ready_go())
                    {
                        vTaskDelay(5 / portTICK_PERIOD_MS);
                        if (INFO_CH376)
                            ESP_LOGI(TAG_usb, "READY GO = ! %d-%d\n", gelen, size_counter);
                    }
                    else
                    {
                        if (DEBUG_CH376)
                            ESP_LOGI(TAG_usb, "READY GO HATASI ! %d\n", size_counter);
                        // close_file();
                        // return 0;
                    }
                }
                else
                {

                    if (INFO_CH376)
                        ESP_LOGI(TAG_usb, "file size !%d-%d \n", file_size, size_counter);

                    close_file();

                    if (size_counter == file_size)
                    {

                        if (INFO_CH376)
                            ESP_LOGI(TAG_usb, "MESAJ OK!\n");
                        vTaskDelay(50 / portTICK_PERIOD_MS);

                        for (int i = 0; i < file_size; i++)
                        {
                            mesajlar[i] = mesaj_bytes[i];
                        }
                        mesajlar[file_size] = '\0';

                        return mesajlar;
                    }

                    return 0;
                }
            }

            close_file();

            if (INFO_CH376)
                ESP_LOGI(TAG_usb, "MESAJ OK!\n");
            vTaskDelay(50 / portTICK_PERIOD_MS);

            for (int i = 0; i < file_size; i++)
            {
                mesajlar[i] = mesaj_bytes[i];
            }
            mesajlar[file_size] = '\0';

            return mesajlar;
        }
        else
        {
            if (DEBUG_CH376)
                ESP_LOGI(TAG_usb, "DOSYA CHECK SIZE HATASI !\n");
            close_file();
            return 0;
        }
    }
    else
    {
        if (DEBUG_CH376)
            ESP_LOGI(TAG_usb, "DOSYA ACMA HATASI !\n");
        return 0;
    }
}
//------------------------------------------------------------------
char *get_vakit()

{

    int file_size = 0;
    int size_counter = 0;

    set_file_name_vakit();
    vTaskDelay(50 / portTICK_PERIOD_MS);

    if (open_file())
    {
        vTaskDelay(50 / portTICK_PERIOD_MS);

        get_file_size();
        vTaskDelay(50 / portTICK_PERIOD_MS);

        file_size = (file_size_bytes[1] << 8) + file_size_bytes[0];

        vakit_length = file_size;

        if (INFO_CH376)
            ESP_LOGI(TAG_usb, "file size !%d \n", file_size);

        if (vakit_length != 9300)
        { // normalde 9300 file size vakit dosyası mı diye bakıyor burada

            if (INFO_CH376)
                ESP_LOGI(TAG_usb, "hatali vakit dosyasi");
            return 0;
        }

        char *vakitler = malloc(file_size + 1);

        // vTaskDelay(50 / portTICK_PERIOD_MS);

        if (check_ready_to_read_multi_bytes(file_size_bytes[0], file_size_bytes[1]))
        {

            vTaskDelay(100 / portTICK_PERIOD_MS);

            while (uart_data[0] != 0)
            {

                if (read_multi_bytes())
                {
                    // vTaskDelay(10 / portTICK_PERIOD_MS);

                    for (int q = 0; q < uart_data[0]; q++)
                    {
                        vakit_bytes[size_counter + q] = uart_data[q + 1];
                    }

                    size_counter = size_counter + uart_data[0];

                    // is_ready = ready_go();

                    // delay(250);

                    if (ready_go())
                    {
                        vTaskDelay(5 / portTICK_PERIOD_MS);
                        if (INFO_CH376)
                            ESP_LOGI(TAG_usb, "READY GO = ! %d-%d\n", gelen, size_counter);
                    }
                    else
                    {
                        if (DEBUG_CH376)
                            ESP_LOGI(TAG_usb, "READY GO HATASI ! %d\n", size_counter);
                        // close_file();
                        // return 0;
                    }
                }
                else
                {

                    if (INFO_CH376)
                        ESP_LOGI(TAG_usb, "file size !%d-%d \n", file_size, size_counter);

                    close_file();

                    if (size_counter == file_size)
                    {

                        if (INFO_CH376)
                            ESP_LOGI(TAG_usb, "VAKIT OK!\n");
                        vTaskDelay(50 / portTICK_PERIOD_MS);

                        for (int i = 0; i < file_size; i++)
                        {
                            vakitler[i] = vakit_bytes[i];
                        }
                        vakitler[file_size] = '\0';

                        return vakitler;
                    }

                    return 0;
                }
            }

            close_file();

            if (INFO_CH376)
                ESP_LOGI(TAG_usb, "VAKIT OK!\n");
            vTaskDelay(50 / portTICK_PERIOD_MS);

            for (int i = 0; i < file_size; i++)
            {
                vakitler[i] = vakit_bytes[i];
            }
            vakitler[file_size] = '\0';
            return vakitler;
        }
        else
        {
            if (DEBUG_CH376)
                ESP_LOGI(TAG_usb, "DOSYA CHECK SIZE HATASI !\n");
            close_file();
            return 0;
        }
    }
    else
    {
        if (DEBUG_CH376)
            ESP_LOGI(TAG_usb, "DOSYA ACMA HATASI !\n");
        return 0;
    }
}
//------------------------------------------------------------------

// int* fun()
// {
//     int A = 10;
//     return (&A);
// }

// char *vakit_cek()
// {
//     char *vakitler = malloc(9676);
//     if (get_vakit())
//     {

//         ESP_LOGI(TAG_usb, "VAKIT OK!\n");
//         vTaskDelay(50 / portTICK_PERIOD_MS);

//         for (int i = 0; i < 9674; i++)
//         {
//             vakitler[i] = vakit_bytes[i];
//         }
//         vakitler[9674] = '\0';
//         return vakitler;
//     }
//     else
//     {
//         ESP_LOGI(TAG_usb, "VAKIT FAIL!\n");
//         return 0;
//     }
// }
// char *mesaj_cek()
// {
//     char *mesajlar = malloc(9676);
//     if (get_mesaj())
//     {
//         ESP_LOGI(TAG_usb, "MESAJ OK!\n");
//         return 0;
//     }
//     else
//     {
//         ESP_LOGI(TAG_usb, "MESAJ FAIL!\n");
//         return 0;
//     }
// }

bool usb_bellek_rutin()
{

    if (!ch376_setup())
    {
        if (DEBUG_CH376)
            ESP_LOGI(TAG_usb, "SETUP Failed!\n");
        return 0;
    }
    else
    {
        if (INFO_CH376)
            ESP_LOGI(TAG_usb, "SETUP OK!\n");
    }

    if (!check_disk())
    {
        if (DEBUG_CH376)
            ESP_LOGI(TAG_usb, "DISK FAIL!\n");
        return 0;
    }
    else
    {
        if (INFO_CH376)
            ESP_LOGI(TAG_usb, "DISK OK!\n");
    }

    return 1;
}

uint8_t usb_bellek_check()
{

    if (ch376_check())
    {
        if (INFO_CH376)
            ESP_LOGI(TAG_usb, "Ch376 Chip OK !\n");
    }
    else
    {
        if (DEBUG_CH376)
            ESP_LOGI(TAG_usb, "Ch376 doesn't respond !\n");
        return 1;
    }

    if (!ch376_setup())
    {
        if (DEBUG_CH376)
            ESP_LOGI(TAG_usb, "SETUP Failed!\n");
        return 2;
    }
    else
    {
        if (INFO_CH376)
            ESP_LOGI(TAG_usb, "SETUP OK!\n");
    }

    if (!check_disk())
    {
        if (DEBUG_CH376)
            ESP_LOGI(TAG_usb, "DISK FAIL!\n");
        return 3;
    }
    else
    {
        if (INFO_CH376)
            ESP_LOGI(TAG_usb, "DISK OK!\n");
    }

    return 0;
}