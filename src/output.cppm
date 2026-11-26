//$ jk config.json
// Root node as object
//	   Object (6 properties) {
//		 version:  String ("1.2.0")
//		 debug:    Bool (true)
//		 servers:  Array [3 items] -> Object { host, port, tls }
//		 paths:    Object { root, cache, logs }
//		 timeout:  Number (3000)
//		 tags:     Array [0 items]
//	   }
// Root node as Value
//	   String("Hello")
module;

module jsonkit:output;

import nlohmann.json;
import std;
std::string format(std::string_view key, nlohmann::basic_json<> val);

namespace jsonkit::output {
void print(nlohmann::basic_json<> &json) {
    if (json.is_object()) {
        for (const auto &i : json.items()) {
            auto key = i.key();
            auto val = i.value();
            std::println("key: {}\nvalue: {}\nvalue type: {}\n", key,
                         val.dump(2), val.type_name());
            // std::println("{}", format(key, val)); // Todo
        }
    } else if (json.is_array() && !json.empty()) {
        std::println("[Array]: {} items", json.size());
			auto first = json[0];
			for(const auto&j:first.items()){
				std::println("{}",j.key());
			}
    }
}
} // namespace jsonkit::output
