#include "notification_policy.hpp"
#include <cassert>
#include <stdexcept>
int main(){
 using namespace notify;
 assert(quiet(1320,480,30)); assert(!quiet(1320,480,600)); assert(!quiet(480,480,600));
 assert(tick_expired(5u,0xfffffff0u,20u)); assert(!tick_expired(10u,5u,20u));
 assert(retry_allowed({2,3})); assert(!retry_allowed({3,3}));
 assert(backoff_seconds(3)==8); assert(backoff_seconds(10)==1024);
 bool bad=false; try{quiet(1440,0,1);}catch(const std::invalid_argument&){bad=true;} assert(bad);
 bad=false; try{tick_expired(1,0,0);}catch(const std::invalid_argument&){bad=true;} assert(bad);
 return 0;
}