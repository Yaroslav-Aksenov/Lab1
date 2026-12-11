#pragma once
#include <stdexcept>
#include <string>

namespace emergency {

    class DamageException : public std::runtime_error {
    public:
        explicit DamageException(const std::string& message)
            : std::runtime_error(message) {}

        ~DamageException() noexcept override = default;
        DamageException(const DamageException&) noexcept = default;
        DamageException& operator=(const DamageException&) noexcept = default;
        DamageException(DamageException&&) noexcept = default;
        DamageException& operator=(DamageException&&) noexcept = default;
    };

} // namespace emergency