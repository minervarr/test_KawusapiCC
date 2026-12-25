// errors.hh (error constructors, Result<T>, engine error mapping) and metadata/config.hh.
#include <string>

#include "arc/http.hh"
#include "check.hh"
#include "core/errors.hh"
#include "metadata/config.hh"

int main() {
    auto e = kb::api_error_response(400, "bad", "error");
    CHECK(e.code == kb::ErrorCode::ApiErrorResponse);
    CHECK_EQ(e.message, std::string("API error 400: bad (status error)"));
    CHECK_EQ(e.api_code, 400);
    CHECK_EQ(kb::auth_error("x").message, std::string("Authentication failed: x"));
    CHECK_EQ(kb::not_found_error("album", "7").message, std::string("album not found: 7"));
    CHECK_EQ(kb::parse_error("abc", "why").message,
             std::string("Failed to parse API response: abc (why)"));
    CHECK(kb::canceled_error().code == kb::ErrorCode::Canceled);

    kb::Result<int> ok(5);
    CHECK(ok.ok());
    CHECK_EQ(ok.value(), 5);
    kb::Result<int> bad(kb::io_error("disk"));
    CHECK(!bad.ok());
    CHECK_EQ(bad.error().message, std::string("I/O error: disk"));
    kb::Result<void> v;
    CHECK(v.ok());

    arc::Error ae;
    ae.kind = arc::ErrorKind::Canceled;
    CHECK(kb::from_engine(ae).code == kb::ErrorCode::Canceled);
    ae.kind = arc::ErrorKind::Tagging;
    ae.message = "t";
    CHECK(kb::from_engine(ae).code == kb::ErrorCode::Metadata);

    // Default metadata config: everything on except Comment.
    kb::MetadataConfig c;
    CHECK(c.is_enabled(kb::MetadataField::Title));
    CHECK(c.is_enabled(kb::MetadataField::Upc));
    CHECK(!c.is_enabled(kb::MetadataField::Comment));
    c.set(kb::MetadataField::Title, false);
    CHECK(!c.is_enabled(kb::MetadataField::Title));
    CHECK(kb::MetadataConfig::all().is_enabled(kb::MetadataField::Comment));
    return 0;
}
