#pragma once
#include <cstdint>
#include <limits>
#include <cmath>

namespace qvpump {
    //NOTE: Pump specs are in mL / min*
    struct infusion_rate {
        // volume
        float liters;
        // time
        float seconds;

        //normalize the rate to liters per second
        infusion_rate normalize() {
            infusion_rate normalized;
            normalized.seconds = 1.0f;
            normalized.liters = liters / seconds;
            return normalized;
        };

        bool normalizable() {
            return seconds != 0.0f && !std::isnan(seconds);
        };
    };

    struct infusion_rate_options {
        infusion_rate* rates;
        uint32_t      count;
    };

    enum infusion_plan_status_flag : uint32_t {
        zero,
        slow,
        exact,
        possible,
        fast,
        impossible
    };

    constexpr uint32_t infusion_rate_count = 2;
    struct infusion_plan {
        infusion_rate         target_rate;
        infusion_rate_options device_options;

        infusion_rate planned_rates[infusion_rate_count];
        float         planned_times[infusion_rate_count];
        uint32_t      planned_indexs[infusion_rate_count];
        int           rate_flag; // 0 slow, 1 eq, 2 possible, 3 fast, 4 impossible
    };
    
    void normalize_infusion_rate_options(infusion_rate_options device_rates) {
        if (!device_rates.rates)
            return;

        for (uint32_t i = 0; i < device_rates.count; i++) {
            if (device_rates.rates[i].normalizable())
                device_rates.rates[i] = device_rates.rates[i].normalize();
        }
    }

    /* Creates an infusion plan, calculates the options which are a best match to reach the outcome 
    @param desired_rate unnormalized flow rate, provide the total volume and total time in seconds
    @param device_rates list of possible infusion rates
    @return infusion_plan details for the infusion rate, stores the original rate, and up to two flow rates, the time to spend for each etc...
    */
    //TODO: Account for epsilon time step, this is the effective clock processing rate for the pump
    qvpump::infusion_plan create_infusion_plan(qvpump::infusion_rate desired_rate, qvpump::infusion_rate_options device_rates) {
        qvpump::infusion_plan plan;
        /* Keep inital parameters */
        plan.target_rate    = desired_rate;
        plan.device_options = device_rates;
        // initial goal, find a rate equal to the desired rate,
        // otherwise find one > than desired rate, and one <,
        // otherwise just <
        float best_negative_delta = -std::numeric_limits<float>::max();//FLT_MIN; //std::numeric_limits<float>::min();
        float best_positive_delta = std::numeric_limits<float>::max();//FLT_MAX;
        uint32_t best_negative_delta_index = device_rates.count + 1;
        uint32_t best_positive_delta_index = device_rates.count + 1;

        // NOTE: a device should always have a do-nothing, zero delivery infusion option!
        if (desired_rate.seconds <= 0.0f) {
            plan.rate_flag = infusion_plan_status_flag::zero;
            plan.planned_rates[0] = infusion_rate{ 0.0f, 0.0f };
            plan.planned_rates[1] = infusion_rate{ 0.0f, 0.0f };
            plan.planned_times[0] = 0.0f;
            plan.planned_times[1] = 0.0f;
            plan.planned_indexs[0] = device_rates.count + 1;
            plan.planned_indexs[1] = device_rates.count + 1;
            return plan;
        }

        if (device_rates.count == 0 || device_rates.count == 0xffffffff || device_rates.rates == nullptr) {
            plan.rate_flag = infusion_plan_status_flag::impossible;
            plan.planned_rates[0] = infusion_rate{ 0.0f, 0.0f };
            plan.planned_rates[1] = infusion_rate{ 0.0f, 0.0f };
            plan.planned_times[0] = 0.0f;
            plan.planned_times[1] = 0.0f;
            plan.planned_indexs[0] = device_rates.count + 1;
            plan.planned_indexs[1] = device_rates.count + 1;
            return plan;
        }

        float desired_lps = desired_rate.normalize().liters;
        for (uint32_t i = 0; i < device_rates.count; i++) {
            // skip because the data is nonsense, cannot create usable unit
            if (!device_rates.rates[i].normalizable())
                continue;

            float device_lps = device_rates.rates[i].normalize().liters;
            float delta = device_lps - desired_lps;

            /* Zero delta is an exact match, immediately return*/
            if (delta == 0.0) {
                plan.planned_rates[0] = desired_rate;
                plan.planned_rates[1] = infusion_rate{ 0.0f, 0.0f };

                plan.planned_indexs[0] = i;
                plan.planned_indexs[1] = device_rates.count + 1;

                plan.planned_times[0] = desired_rate.seconds;
                plan.planned_times[0] = 0.0f;

                plan.rate_flag = infusion_plan_status_flag::exact;
                return plan;
            }
            //only report first instance, may have duplicate 0s or other numbers
            //assume low index is correct, we calculate planned_times out of this loop
            if (delta < best_positive_delta && delta > 0.0f) {
                best_positive_delta = delta;
                best_positive_delta_index = i;
                plan.planned_rates[0] = device_rates.rates[i];
                plan.planned_indexs[0] = i;
            }

            if (delta > best_negative_delta && delta < 0.0f) {
                best_negative_delta = delta;
                best_negative_delta_index = i;
                plan.planned_rates[1] = device_rates.rates[i];
                plan.planned_indexs[1] = i;
            }
        }

        // we have two distinct rates quantize as best as possible to get the volume of infusion delivered as close as possible but not over!
        if (best_negative_delta_index < device_rates.count && best_positive_delta_index < device_rates.count) {
            plan.rate_flag = infusion_plan_status_flag::possible;

            float fast_lps = plan.planned_rates[0].normalize().liters;
            float slow_lps = plan.planned_rates[1].normalize().liters;

            float delta_lps = fast_lps - slow_lps;
            float delta_desired_lps = desired_lps - slow_lps;

            float time_ratio_fast_to_slow = delta_desired_lps / delta_lps;

            plan.planned_rates[0] = plan.planned_rates[0].normalize();
            plan.planned_rates[1] = plan.planned_rates[1].normalize();
            plan.planned_times[0] = desired_rate.seconds * time_ratio_fast_to_slow;
            plan.planned_times[1] = desired_rate.seconds - plan.planned_times[0];

            return plan;
        }

        // we have one rate possible which is too fast or too slow for the desired infusion!
        if (best_positive_delta_index < device_rates.count) {
            plan.rate_flag = infusion_plan_status_flag::fast;

            plan.planned_rates[0] = plan.planned_rates[0].normalize();
            plan.planned_times[0] = (desired_rate.liters / plan.planned_rates[0].liters);
            //plan.planned_indexs[0] = ;

            /* Disable */
            plan.planned_rates[1]  = infusion_rate{ 0.0f, 0.0f };
            plan.planned_times[1]  = 0.0f;
            plan.planned_indexs[1] = device_rates.count + 1;

            return plan;
        }
        else if (best_negative_delta_index < device_rates.count) {
            plan.rate_flag = infusion_plan_status_flag::slow;

            plan.planned_rates[0] = plan.planned_rates[1].normalize();
            plan.planned_times[0] = (desired_rate.liters / plan.planned_rates[0].liters);
            plan.planned_indexs[0] = plan.planned_indexs[1];

            plan.planned_rates[1] = infusion_rate{ 0.0f, 0.0f };
            plan.planned_times[1] = 0.0f;
            plan.planned_indexs[1] = device_rates.count + 1;

            return plan;
        }

        plan.rate_flag = infusion_plan_status_flag::impossible;
        return plan;
    };
};