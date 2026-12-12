#pragma once

#include <memory>
#include <string>
#include <vector>

namespace pxs::texshare {

struct Source {
    std::string id;    // Used to open the receiver.
    std::string name;  // Display name.
};

}  // namespace pxs::texshare
