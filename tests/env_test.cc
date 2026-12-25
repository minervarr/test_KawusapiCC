// core/credentials: .env parse/load/save and the web-player bundle helpers that need no network.
// argv[1] = work directory (created here, under the build dir). Values are fake fixtures.
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "check.hh"
#include "core/credentials.hh"

static void write(const std::string &p, const std::string &c) {
    std::ofstream(p, std::ios::binary | std::ios::trunc) << c;
}
static std::string read(const std::string &p) {
    std::ifstream in(p, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

int main(int argc, char **argv) {
    CHECK(argc == 2);
    std::filesystem::create_directories(argv[1]);
    const std::string dir = argv[1];
    const std::string env = dir + "/test.env";

    // Missing file: parse_env_file errors, load_app_credentials yields "none" (not an error).
    std::filesystem::remove(env);
    CHECK(!kb::parse_env_file(env).ok());
    auto none = kb::load_app_credentials(env);
    CHECK(none.ok());
    CHECK(!none.value().has_value());

    // Parsing: comments/blank lines skipped, quotes stripped, other keys kept.
    write(env, "# comment\n\nOTHER=keep\nQOBUZ_APP_ID=\"id123\"\nQOBUZ_APP_SECRET='sec456'\n");
    auto pairs = kb::parse_env_file(env);
    CHECK(pairs.ok());
    CHECK_EQ(pairs.value().size(), size_t(3));
    auto creds = kb::load_app_credentials(env);
    CHECK(creds.ok() && creds.value().has_value());
    CHECK_EQ(creds.value()->first, std::string("id123"));
    CHECK_EQ(creds.value()->second, std::string("sec456"));

    // Only one of the two keys -> "none".
    write(env, "QOBUZ_APP_ID=only\n");
    CHECK(!kb::load_app_credentials(env).value().has_value());

    // Save preserves unrelated lines, replaces the commented placeholder, appends the missing key.
    write(env, "OTHER=keep\n# QOBUZ_APP_ID=\n");
    CHECK(kb::save_app_credentials(env, "newid", "newsecret").ok());
    std::string out = read(env);
    CHECK(out.find("OTHER=keep") != std::string::npos);
    CHECK(out.find("QOBUZ_APP_ID=newid") != std::string::npos);
    CHECK(out.find("QOBUZ_APP_SECRET=newsecret") != std::string::npos);
    CHECK(out.find("# QOBUZ_APP_ID=") == std::string::npos);
    auto again = kb::load_app_credentials(env);
    CHECK(again.value().has_value() && again.value()->first == "newid");

    // Pure helpers.
    CHECK_EQ(kb::detail::capitalize_first_letter("europe"), std::string("Europe"));
    CHECK(!kb::detail::extract_bundle_url("<html>no script here</html>").ok());
    auto url = kb::detail::extract_bundle_url(
        "<html><script src=\"/resources/9.9.9-b001/bundle.js\"></script></html>");
    CHECK(url.ok());
    CHECK(url.value().find("bundle.js") != std::string::npos);
    return 0;
}
