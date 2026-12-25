// metadata/performers: performer string parsing, role extraction, composer deduplication.
#include <set>
#include <string>
#include <vector>

#include "check.hh"
#include "metadata/performers.hh"

using V = std::vector<std::string>;

int main() {
    const std::string s =
        "Miles Davis, MainArtist, Composer - John Coltrane, Performer - Teo Macero, Producer"
        " - Gil Evans, Lyricist, Composer";
    auto parsed = kb::parse_performers(s);
    CHECK_EQ(parsed.size(), size_t(4));
    CHECK_EQ(parsed[0].first, std::string("Miles Davis"));
    CHECK_EQ(parsed[0].second, (V{"MainArtist", "Composer"}));
    CHECK_EQ(parsed[2].second, (V{"Producer"}));

    CHECK_EQ(kb::extract_artist_names_from_performers(s, {}), (V{"Miles Davis", "John Coltrane"}));
    // Names in `existing` are skipped.
    CHECK_EQ(kb::extract_artist_names_from_performers(s, {"Miles Davis"}), (V{"John Coltrane"}));
    CHECK_EQ(kb::extract_composers_from_performers(s), (V{"Miles Davis", "Gil Evans"}));
    CHECK_EQ(kb::extract_producers_from_performers(s), (V{"Teo Macero"}));
    // "Executive Producer" is not an exact "Producer" role.
    CHECK(kb::extract_producers_from_performers("Someone, Executive Producer").empty());

    // In-batch duplicates are removed.
    CHECK_EQ(kb::extract_composers_from_performers("A B, Composer - A B, Lyricist"), (V{"A B"}));

    CHECK_EQ(kb::normalize_composer_name("  J. S. Bach-Jr,  "), std::string("j s bach jr"));
    CHECK(kb::is_duplicate_composer("Bach", {"johann bach"}));          // substring match
    CHECK(!kb::is_duplicate_composer("Mozart", {"johann bach"}));
    CHECK(kb::parse_performers("").size() == 1);  // one empty group, as the Rust original
    return 0;
}
