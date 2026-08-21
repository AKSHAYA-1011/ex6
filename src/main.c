#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/sys/printk.h>
#include <zephyr/devicetree.h>


/*
 * Get the TMP102 node from Device Tree.
 */
#define TMP102_NODE DT_NODELABEL(tmp102)


/*
 * Get the sensor device.
 */
static const struct device *const sensor =
    DEVICE_DT_GET(TMP102_NODE);


int main(void)
{
    int ret;

    printk("\n");
    printk("==============================\n");
    printk("Exercise 6 - I2C Temperature\n");
    printk("==============================\n");


    /*
     * Check whether the sensor device is ready.
     */
    if (!device_is_ready(sensor))
    {
        printk("ERROR: TMP102 device is not ready\n");
        return 0;
    }

    printk("TMP102 sensor is ready\n");
    printk("Reading temperature...\n\n");


    while (1)
    {
        /*
         * Ask the sensor driver to fetch
         * the latest measurement.
         */
        ret = sensor_sample_fetch(sensor);

        if (ret < 0)
        {
            printk("ERROR: Failed to fetch temperature: %d\n",
                   ret);

            k_sleep(K_SECONDS(1));
            continue;
        }


        /*
         * Get the temperature channel.
         */
        struct sensor_value temperature;

        ret = sensor_channel_get(
            sensor,
            SENSOR_CHAN_AMBIENT_TEMP,
            &temperature
        );


        if (ret < 0)
        {
            printk("ERROR: Failed to read temperature: %d\n",
                   ret);

            k_sleep(K_SECONDS(1));
            continue;
        }


        /*
         * Print temperature.
         *
         * val1 = integer part
         * val2 = fractional part in millionths
         */
        printk("Temperature: %d.%06d °C\n",
               temperature.val1,
               temperature.val2);


        /*
         * Wait one second.
         */
        k_sleep(K_SECONDS(1));
    }

    return 0;
}