#include <gtest/gtest.h>

#include "PiSubmarine/Ballast/Telemetry/Chipset/Provider.h"
#include "PiSubmarine/Chipset/Api/IClient.h"
#include "PiSubmarine/Error/Api/MakeError.h"

namespace PiSubmarine::Ballast::Telemetry::Chipset
{
    namespace
    {
        class ChipsetClientStub final : public ::PiSubmarine::Chipset::IClient
        {
        public:
            Error::Api::Result<NormalizedFraction> BallastPositionResult = NormalizedFraction{0.0};

            [[nodiscard]] Error::Api::Result<::PiSubmarine::Chipset::Api::Status> GetStatus() const override
            {
                return ::PiSubmarine::Chipset::Api::Status{0};
            }

            [[nodiscard]] Error::Api::Result<std::chrono::seconds> GetRtc() override
            {
                return std::chrono::seconds{0};
            }

            [[nodiscard]] Error::Api::Result<void> SetRtc(const std::chrono::seconds&) override
            {
                return {};
            }

            [[nodiscard]] Error::Api::Result<Volts> GetChipsetVoltage() override
            {
                return Volts{0.0};
            }

            [[nodiscard]] Error::Api::Result<Volts> GetRegulator5Voltage() override
            {
                return Volts{0.0};
            }

            [[nodiscard]] Error::Api::Result<Volts> GetRegulatorPiVoltage() override
            {
                return Volts{0.0};
            }

            [[nodiscard]] Error::Api::Result<NormalizedFraction> GetBallastPosition() override
            {
                return BallastPositionResult;
            }

            [[nodiscard]] Error::Api::Result<Celsius> GetChipsetTemperature() override
            {
                return Celsius{0.0};
            }

            [[nodiscard]] Error::Api::Result<Celsius> GetChargerTemperature() override
            {
                return Celsius{0.0};
            }

            [[nodiscard]] Error::Api::Result<Amperes> GetChargerBusCurrent() override
            {
                return Amperes{0.0};
            }

            [[nodiscard]] Error::Api::Result<Amperes> GetBatteryCurrent() override
            {
                return Amperes{0.0};
            }

            [[nodiscard]] Error::Api::Result<Volts> GetChargerBusVoltage() override
            {
                return Volts{0.0};
            }

            [[nodiscard]] Error::Api::Result<Volts> GetBatteryVoltage() override
            {
                return Volts{0.0};
            }

            [[nodiscard]] Error::Api::Result<Volts> GetChargerSystemVoltage() override
            {
                return Volts{0.0};
            }

            [[nodiscard]] Error::Api::Result<Celsius> GetBatteryTemperature() override
            {
                return Celsius{0.0};
            }

            [[nodiscard]] Error::Api::Result<void> SendCommand(::PiSubmarine::Chipset::Api::Command) override
            {
                return {};
            }
        };
    }

    TEST(ProviderTest, ReturnsBallastPositionFromChipsetClient)
    {
        ChipsetClientStub chipsetClient;
        chipsetClient.BallastPositionResult = NormalizedFraction{0.625};

        const Provider provider(chipsetClient);

        const auto stateResult = provider.GetState();
        ASSERT_TRUE(stateResult.has_value());
        ASSERT_TRUE(stateResult->Position.has_value());
        EXPECT_DOUBLE_EQ(static_cast<double>(*stateResult->Position), 0.625);
    }

    TEST(ProviderTest, ForwardsChipsetErrors)
    {
        ChipsetClientStub chipsetClient;
        chipsetClient.BallastPositionResult = std::unexpected(
            Error::Api::MakeError(Error::Api::ErrorCondition::NotReady));

        const Provider provider(chipsetClient);

        const auto stateResult = provider.GetState();
        ASSERT_FALSE(stateResult.has_value());
        EXPECT_EQ(stateResult.error().Condition, Error::Api::ErrorCondition::NotReady);
    }
}
