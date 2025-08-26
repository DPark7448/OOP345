#include <memory>
#include "list.h"
#include "element.h"
#include "utilities.h"

using namespace std;

namespace seneca {
	List<Product> mergeRaw(const List<Description>& desc, const List<Price>& price)
	{
		List<Product> priceList;
	

		for (unsigned int i = 0; i < desc.size(); i++)
		{
			for (unsigned int j = 0; j < price.size(); j++)
			{
				if (desc[i].code == price[j].code)
				{
					Product* product = new Product(desc[i].desc, price[j].price);
					if (!(desc[i].code))
					{
						delete product;
						throw std::string("*** Negative prices are invalid ***");
					}
					else
					{
						try
						{
							product->validate();
						}
						catch (std::string err)
						{
							delete product;
							throw std::string(err);
						}
					}
					priceList += product;
					delete product;
				}
			}
		}

		return priceList;
	}

	List<Product> mergeSmart(const List<Description>& desc, const List<Price>& price) {
		List<Product> priceList;
		for (size_t i = 0; i < desc.size(); ++i)
		{
			for (size_t j = 0; j < price.size(); ++j)
			{
				if (desc[i].code == price[j].code)
				{
					try
					{
						auto product = std::make_unique<Product>(desc[i].desc, price[j].price);
						product->validate(); 
						priceList += std::move(product); 
					}
					catch (const std::string& err)
					{
						
						throw;
					}
				}
			}
		}
		return priceList;
	}
}