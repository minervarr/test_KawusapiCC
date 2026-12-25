// core/json: flexible deserialization helpers and parse_json error boundary (no network).
#include <string>

#include "check.hh"
#include "core/json.hh"

int main() {
    using nlohmann::json;
    // flexible_name: string, {"display"} object, or other scalar.
    CHECK_EQ(*kb::jsonu::flexible_name(json::parse(R"({"name":"Miles"})"), "name"), std::string("Miles"));
    CHECK_EQ(*kb::jsonu::flexible_name(json::parse(R"({"name":{"display":"Davis"}})"), "name"),
             std::string("Davis"));
    CHECK(!kb::jsonu::flexible_name(json::parse(R"({"name":null})"), "name").has_value());
    CHECK(!kb::jsonu::flexible_name(json::parse(R"({})"), "name").has_value());
    // flexible_string_id: number is stringified.
    CHECK_EQ(*kb::jsonu::flexible_string_id(json::parse(R"({"id":42})"), "id"), std::string("42"));
    CHECK_EQ(*kb::jsonu::flexible_string_id(json::parse(R"({"id":"x9"})"), "id"), std::string("x9"));

    // Models: Artist with object name and a URL-string picture (dropped).
    auto a = kb::parse_json<kb::Artist>(R"({"id":3,"name":{"display":"Bill Evans"},"picture":"http://x/y.jpg"})");
    CHECK(a.ok());
    CHECK_EQ(*a.value().id, 3);
    CHECK_EQ(*a.value().name, std::string("Bill Evans"));
    CHECK(!a.value().picture.has_value());

    // FileUrl: code can be a number.
    auto f = kb::parse_json<kb::FileUrl>(R"({"track_id":1,"url":"https://h/f","format_id":27,"code":404})");
    CHECK(f.ok());
    CHECK_EQ(*f.value().url, std::string("https://h/f"));
    CHECK_EQ(*f.value().code, std::string("404"));

    // Search response with pagination.
    auto s = kb::parse_json<kb::ArtistSearchResponse>(
        R"({"artists":{"items":[{"id":1,"name":"A"},{"id":2,"name":"B"}],"total":2,"limit":10,"offset":0}})");
    CHECK(s.ok());
    CHECK_EQ(s.value().artists.items->size(), size_t(2));
    CHECK_EQ(*s.value().artists.total, 2);

    // Invalid JSON becomes an ApiResponseParse error; long bodies are truncated to 500 chars + "...".
    auto bad = kb::parse_json<kb::Artist>("not json");
    CHECK(!bad.ok());
    CHECK(bad.error().code == kb::ErrorCode::ApiResponseParse);
    auto longbad = kb::parse_json<kb::Artist>(std::string(600, 'x'));
    CHECK(!longbad.ok());
    CHECK(longbad.error().message.find(std::string(500, 'x') + "...") != std::string::npos);
    CHECK(longbad.error().message.find(std::string(501, 'x')) == std::string::npos);
    return 0;
}
