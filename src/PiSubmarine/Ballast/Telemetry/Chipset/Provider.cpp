#include "PiSubmarine/Ballast/Telemetry/Chipset/Provider.h"

#include "PiSubmarine/Chipset/Api/IClient.h"

namespace PiSubmarine::Ballast::Telemetry::Chipset
{
    Provider::Provider(::PiSubmarine::Chipset::IClient& chipsetClient)
        : m_ChipsetClient(&chipsetClient)
    {
    }

    Error::Api::Result<Api::State> Provider::GetState() const
    {
        const auto ballastPositionResult = m_ChipsetClient->GetBallastPosition();
        if (!ballastPositionResult.has_value())
        {
            return std::unexpected(ballastPositionResult.error());
        }

        return Api::State{
            .Position = ::PiSubmarine::Ballast::BallastFillFraction{*ballastPositionResult}
        };
    }
}
