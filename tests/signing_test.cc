// signing.hh: MD5 request signature. Expected digests computed independently (python hashlib.md5).
#include <string>
#include <utility>
#include <vector>

#include "check.hh"
#include "core/signing.hh"

int main() {
    // Parameters are sorted by key before hashing: input "GET/album/search" + limit20 + querymiles davis + secret.
    std::vector<std::pair<std::string, std::string>> params{{"query", "miles davis"}, {"limit", "20"}};
    std::string sig = kb::sign_request("GET", "/album/search", params, "SECRET");
    CHECK_EQ(sig, std::string("b43726961ef2beaed78dc6ad6af36c16"));
    CHECK_EQ(params.front().first, std::string("limit"));  // sorted in place

    // Order of the input does not matter.
    std::vector<std::pair<std::string, std::string>> params2{{"limit", "20"}, {"query", "miles davis"}};
    CHECK_EQ(kb::sign_request("GET", "/album/search", params2, "SECRET"), sig);

    // A different secret gives a different signature.
    CHECK(kb::sign_request("GET", "/album/search", params2, "OTHER") != sig);

    // Fixed-format track URL signature.
    CHECK_EQ(kb::sign_track_file_url(27, 12345, "1700000000.5", "SECRET"),
             std::string("6aafb73e7600193d359963a0f5472d6e"));
    return 0;
}
