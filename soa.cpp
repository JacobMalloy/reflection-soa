#include <string_view>
#include <print>
#include <array>
#include <complex>
#include <experimental/meta>


void combine_step(std::array<std::complex<double>,4096>& even,std::array<std::complex<double>,4096>& odd,const std::array<std::complex<double>,4096>& factor){
    for(std::size_t i=0;i<even.size();i++){
        auto tmp = odd[i]*factor[i];
        odd[i] = even[i]-tmp;
        even[i] = even[i]+tmp;
    }
}




template<typename S>
consteval auto member_named(std::string_view name) {
  auto ctx = std::meta::access_context::current();
  for (std::meta::info field : nonstatic_data_members_of(^^S, ctx)) {
    if (has_identifier(field) && identifier_of(field) == name)
      return field;
  }
  throw std::runtime_error("Could Not Find member name");
}

template<typename T, size_t N>
class SOA {
private:
    struct storage;
    consteval {
        auto ctx = std::meta::access_context::unchecked();

        std::vector<std::meta::info> old_members = nonstatic_data_members_of(^^T, ctx);
        std::vector<std::meta::info> new_members = {};
        for (std::meta::info member : old_members) {
            auto array_type = substitute(^^std::array, {
                type_of(member),
                std::meta::reflect_constant(N),
            });
            auto mem_descr = data_member_spec(array_type, {.name = identifier_of(member)});
            new_members.push_back(mem_descr);
        }
        define_aggregate(^^storage,new_members);
    }
    storage data;
public:
    struct reference{
        class SOA & ref;
        size_t index;
        public:
        operator T() const{
            constexpr auto ctx = std::meta::access_context::unchecked();
            T rv{};
            template for(constexpr auto element:std::define_static_array(std::meta::nonstatic_data_members_of(^^T,ctx))){
                rv.[:element:] = ref.data.[:member_named<decltype(ref.data)>(std::meta::identifier_of(element)):][index];
            }
            return rv;
        }

        reference& operator=(const T& other){
            constexpr auto ctx = std::meta::access_context::unchecked();
            template for(constexpr auto element:std::define_static_array(std::meta::nonstatic_data_members_of(^^T,ctx))){
                ref.data.[:member_named<decltype(ref.data)>(std::meta::identifier_of(element)):][index] = other.[:element:];
            }
            return *this;
        }
    };

    size_t size(){
        return N;
    }

    auto operator[](int index){
        return reference{.ref=*this,.index=static_cast<size_t>(index)};
    }
};

using tmp_type = std::complex<double>;

void combine_step2(SOA<std::complex<double>,4096>& even,SOA<std::complex<double>,4096>& odd,SOA<std::complex<double>,4096>& factor){
    for(std::size_t i=0;i<4096;i++){
        auto tmp = tmp_type(odd[i])*tmp_type(factor[i]);
        odd[i] = tmp_type(even[i])-tmp;
        even[i] = tmp_type(even[i])+tmp;
    }
}

struct tmp_complex{
    double tmp;
    double tmp2;
};



