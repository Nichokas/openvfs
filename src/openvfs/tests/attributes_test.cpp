// SPDX-License-Identifier: GPL-3.0-or-later

#include "openvfs/openvfs.h"

#include <iostream>

namespace {
int failures = 0;

void check(bool ok, const char *what)
{
    std::cerr << (ok ? "ok   : " : "FAIL : ") << what << std::endl;
    failures += !ok;
}
}

int main()
{
    using namespace OpenVFS;

    const auto placeholder = PlaceHolderAttributes::create("/f", "etag", "id", 6).toData();
    check(PlaceHolderAttributes::fromData("/f", placeholder).isOk(), "placeholder attributes can be read");
    const auto registration = Registration("/", "owner").toData();
    check(Registration::fromData("/", registration).isOk(), "registration info can be read");

    const std::vector<uint8_t> garbage{'g', 'a', 'r'};
    const std::vector<uint8_t> truncated{placeholder.cbegin(), placeholder.cend() - 1};
    for (const auto &data : {garbage, truncated, registration}) {
        const auto attributes = PlaceHolderAttributes::fromData("/f", data);
        check(!attributes.isOk(), "invalid placeholder attributes are rejected");
        check(attributes.state != Constants::States::Hydrated, "a file with invalid attributes does not pass as hydrated");
    }
    for (const auto &data : {garbage, placeholder}) {
        check(!Registration::fromData("/", data).isOk(), "invalid registration info is rejected");
    }
    return failures == 0 ? 0 : 1;
}
