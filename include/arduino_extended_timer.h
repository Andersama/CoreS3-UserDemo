#pragma once
#include <cstdint>
#include <Arduino.h>

struct extended_timer {
  uint64_t last_ms = 0;

  uint64_t millis() {
    uint64_t now = ::millis();
    const unsigned long small_timer_bytes = sizeof(decltype(::millis()));
    // compiler should optimize this away, this is constant
    if (small_timer_bytes == sizeof(decltype(last_ms))) {
      return last_ms = now;
    } else {
      // we match how the original timer would overflow
      uint64_t since_ms = (uint64_t)now - 
        //convert our new 64bit structure into it's lopped off counterpart to match what ::millis returns
        (last_ms & (~uint64_t(0) >> (64u - small_timer_bytes*8)));
      // then accumulate that difference into our "timer"
      last_ms += since_ms;
      return last_ms;
    }
  }

  uint64_t last_millis() {
    return last_ms;
  }

  uint64_t since_last_millis() {
    uint64_t p = last_ms;
    uint64_t n = millis();
    return n-p;
  }
};

struct basic_timer {
  uint32_t last_ms = 0;

  uint32_t millis() {
    last_ms = millis();
    return last_ms;
  };

  uint32_t last_millis() {
    return last_ms;
  };
  
  uint32_t since_last_millis() {
    uint32_t p = last_ms;
    uint32_t n = millis();
    return n-p;
  };
};