/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/drivers/gpio.h>

#define PWM_PERIOD_USEC 40U
#define PWM_DUTY_PERCENT 40U

static const struct pwm_dt_spec fan_pwm = PWM_DT_SPEC_GET(DT_ALIAS(fan_pwm));

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

static uint32_t pulse_from_duty(uint32_t period_ns, uint8_t duty_percent)
{
	if (duty_percent > 100U) {
		duty_percent = 100U;
	}

	return (uint32_t)(((uint64_t)period_ns * duty_percent) / 100U);
}

int main(void)
{
	const uint32_t period_ns = PWM_USEC(PWM_PERIOD_USEC);
	const uint32_t pulse_ns = pulse_from_duty(period_ns, PWM_DUTY_PERCENT);
	int ret;

	if (!pwm_is_ready_dt(&fan_pwm)) {
		printk("Error: PWM device %s is not ready\n", fan_pwm.dev->name);
		return 0;
	}

	ret = pwm_set_dt(&fan_pwm, period_ns, pulse_ns);
	if (ret != 0) {
		printk("Error %d: failed to configure PWM\n", ret);
		return 0;
	}


	if (!gpio_is_ready_dt(&led)) {
		return 0;
	}

	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		return 0;
	}

	while (1) {
		k_sleep(K_SECONDS(1));
		gpio_pin_toggle_dt(&led);
	}

	return 0;
}
