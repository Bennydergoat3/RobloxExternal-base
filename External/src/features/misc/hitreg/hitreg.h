#pragma once
#include "../../../utility/cache/cache.h"
#include <vector>

namespace thenwefuckin::misc::hitreg
{
    struct event
    {
        node character;
    };

    void poll();
    const std::vector<event>& events();
}
