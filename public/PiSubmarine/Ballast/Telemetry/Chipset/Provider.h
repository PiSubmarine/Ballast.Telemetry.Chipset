#pragma once

#include "PiSubmarine/Ballast/Telemetry/Api/IProvider.h"

namespace PiSubmarine::Chipset
{
    class IClient;
}

namespace PiSubmarine::Ballast::Telemetry::Chipset
{
    class Provider final : public Api::IProvider
    {
    public:
        explicit Provider(::PiSubmarine::Chipset::IClient& chipsetClient);

        [[nodiscard]] Error::Api::Result<Api::State> GetState() const override;

    private:
        ::PiSubmarine::Chipset::IClient* m_ChipsetClient;
    };
}
