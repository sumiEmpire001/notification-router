#pragma once
#include <cstdint>
#include <stdexcept>
namespace notify {
inline bool quiet(unsigned start,unsigned end,unsigned minute){
 if(start>=1440 || end>=1440 || minute>=1440) throw std::invalid_argument("minute outside day");
 if(start==end) return false;
 return start<end ? (minute>=start && minute<end) : (minute>=start || minute<end);
}
inline bool tick_expired(std::uint32_t now,std::uint32_t then,std::uint32_t ttl){
 if(ttl==0 || ttl>=0x80000000u) throw std::invalid_argument("ttl must be within modular half-range");
 return static_cast<std::uint32_t>(now-then)>=ttl;
}
struct Retry { unsigned attempts; unsigned limit; };
inline bool retry_allowed(const Retry& r){
 if(r.limit==0 || r.limit>20) throw std::invalid_argument("retry limit must be 1..20");
 return r.attempts<r.limit;
}
inline std::uint32_t backoff_seconds(unsigned attempt){
 if(attempt>10) throw std::invalid_argument("attempt too large");
 const std::uint32_t v=1u<<attempt;
 return v>3600u?3600u:v;
}
}