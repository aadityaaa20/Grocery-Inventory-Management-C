#include<stdio.h>
#include <time.h>
#include <termios.h>
#include <unistd.h>
#include<string.h>

const char* class_name(int cls);
                   
  struct product{
    int product_id;
    char product_type[30];
    char brand_name[30];
    float price;
    char unit[10];
    char mfg_date[15];
    char exp_date[15];
    int quantity;
    int reorder_class;   // 1=Premium/costly, 2=New/trial, 3=Regular/fast-moving
   };

   struct dealer{
  
    int dealer_id;
    char dealer_name[50];
    char contact_number[11];
    char last_purchase_date[15];
    int last_purchase_quantity;
    float last_payment;
};
  struct purchase
{
    int purchase_id;
    int product_id;
    int dealer_id;
    int quantity;
    float purchase_price;
    float total_amount;
    char purchase_date[15];
};   

                               struct dealer dealers[100];
                               int dealercount = 0;
   
                               struct product products[100];
                               int productcount=0;  
                               
                               struct purchase purchases[500];
                               int purchasecount = 0;


                               int login()
                           {
                               char username[30];
                               char password[30];
                               int i = 0;
                               char ch;
                               struct termios oldt, newt;

                     printf("enter username:");
                     scanf("%29s", username);

                     getchar(); // Clear the newline left by scanf

                     printf("enter the password:");

                     tcgetattr(STDIN_FILENO, &oldt);
                     newt = oldt;
                     newt.c_lflag &= ~(ICANON | ECHO);
                     tcsetattr(STDIN_FILENO, TCSANOW, &newt);

                     while (1)
                 {
                     read(STDIN_FILENO, &ch, 1);

                     if (ch == '\n' || ch == '\r')
                 { 
                     password[i] = '\0';
                    break;
                 }
                    else if (ch == 127 || ch == '\b')
                 {
                    if (i > 0)
                 {
                     i--;
                     printf("\b \b");
                     fflush(stdout);
                  }
               }
    else if (i < 29)
    {
        password[i++] = ch;
        printf("*");
        fflush(stdout);
    }
}

tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

printf("\n");

if (strcmp(username, "admin") == 0 &&
    strcmp(password, "1234") == 0)
{
    printf("welcome user\n");
    return 1;
}
else
{
    printf("invalid username or password\n");
    return 0;
}

}
                                   

                                  
                            void save_product();
                            void check_low_stock(void);
                            void add_dealer(void);
                            void save_dealer(void);
                            void load_dealer(void);

                            void load_product()
                            {
                              FILE * fp;
                              fp=fopen("products.dat","rb");
                               
                              if(fp==NULL)
                              {
                                printf("error:products.dat file could not be opened.\n");
                                return;
                              }
                              productcount=0;

                              while (productcount < 100 && (fread(&products[productcount], sizeof(struct product), 1, fp)==1))
                              {
                                productcount++;
                              }
                              fclose(fp);
                              printf("data loaded sucessfully! total porducts =%d\n",productcount);

                            }
                            void add_product()
                            {
                              if(productcount>=100)
                              {
                                printf("Product limit reached. Cannot add more products.\n");
                                return;
                              }

                              struct product *p = &products[productcount];
                              printf("\nEnter product ID: ");
                              scanf("%d", &p->product_id);

                              printf("\nEnter product type: "); 
                              scanf("%s", p->product_type);

                              printf("\nenter brand name: ");
                              scanf("%s", p->brand_name);

                              printf("\nEnter price: ");
                              scanf("%f", &p->price);

                              printf("\nEnter unit: ");
                              scanf("%s", p->unit);

                              printf("\nEnter manufacturing date (YYYY-MM-DD): ");
                              scanf("%s", p->mfg_date);

                              printf("\nEnter expiry date (YYYY-MM-DD): ");
                              scanf("%s", p->exp_date);

                              printf("\nEnter quantity: ");
                              scanf("%d", &p->quantity);

                              printf("\nProduct class (1=Premium/costly, 2=New/Trial, 3=Regular/fast-moving): ");
                              scanf("%d", &p->reorder_class);
                              if(p->reorder_class < 1 || p->reorder_class > 3)
                               p->reorder_class = 3;

                              productcount++;
                              save_product();



                            }
                            
                              void save_product()
                              {
                                FILE *fp;
                                fp=fopen("products.dat","wb");
                                if(fp==NULL)
                                {
                                  printf("Error opening file for writing.\n");
                                  return;
                                }
                                fwrite(products,sizeof(struct product),productcount,fp);
                                fclose(fp);
                                printf("data saved successfully! total products = %d\n", productcount);
                              }
                    


                            void view_products()
                            {
                              
                             if(productcount==0)
                             {
                              printf("no product available\n");
                              return;
                             }
                              printf("\n===== ALL PRODUCTS =====\n");

                              for(int i = 0; i < productcount; i++)
                             {
                                 printf("\nProduct %d\n", i + 1);

                                 printf("Product ID: %d\n", products[i].product_id);
                                 printf("Product Type: %s\n", products[i].product_type);
                                 printf("Brand Name: %s\n", products[i].brand_name);
                                 printf("Price: %.2f\n", products[i].price);
                                 printf("Unit: %s\n", products[i].unit);
                                 printf("Manufacturing Date: %s\n", products[i].mfg_date);
                                 printf("Expiry Date: %s\n", products[i].exp_date);
                                 printf("Quantity: %d\n", products[i].quantity);
                                 printf("Class: %s\n", class_name(products[i].reorder_class));

                                  printf("-----------------------------\n");
                           }
                       }
                       

                                  void delete_product()
                          {
                                  int id;
                                 int found = 0;

                                  printf("\nEnter Product ID to delete: ");
                                  scanf("%d", &id);

                                  for(int i = 0; i < productcount; i++)
                               {                                
                                 if(products[i].product_id == id)
                       {
                                 found = 1;

                                printf("\nProduct found: %s\n", products[i].brand_name);

                               for(int j = i; j < productcount - 1; j++)
                         {
                               products[j] = products[j + 1];
                           }

                               productcount--;

                                save_product();

                               printf("\nProduct deleted successfully!\n");
                               break;
                              }
                           }

                              if(found == 0)
                         {
                               printf("\nProduct ID not found!\n");
                             }
                          }

                          void update_product()
                      {
                              int id;
                                 int found = 0;

                               printf("\nEnter Product ID to update: ");
                               scanf("%d", &id);

                          for(int i = 0; i < productcount; i++)
                    {
                           if(products[i].product_id == id)
                     {
                               found = 1;

                             printf("\nProduct found!\n");

                              printf("Current Product Type: %s\n", products[i].product_type);
                              printf("Enter new Product Type: ");
                              scanf("%s", products[i].product_type);

                              printf("Current Brand Name: %s\n", products[i].brand_name);
                              printf("Enter new Brand Name: ");
                              scanf("%s", products[i].brand_name);

                             printf("Current Price: %.2f\n", products[i].price);
                             printf("Enter new Price: ");
                             scanf("%f", &products[i].price);

                             printf("Current Unit: %s\n", products[i].unit);
                             printf("Enter new Unit: ");
                             scanf("%s", products[i].unit);

                             printf("Current Manufacturing Date: %s\n", products[i].mfg_date);
                             printf("Enter new Manufacturing Date: ");
                             scanf("%s", products[i].mfg_date);

                           printf("Current Expiry Date: %s\n", products[i].exp_date);
                           printf("Enter new Expiry Date: ");
                           scanf("%s", products[i].exp_date);

                           printf("Current Quantity: %d\n", products[i].quantity);
                           printf("Enter new Quantity: ");
                           scanf("%d", &products[i].quantity);

                           printf("Current Class: %s\n", class_name(products[i].reorder_class));
                           printf("Enter new Class (1=Premium, 2=Trial, 3=Regular): ");
                           scanf("%d", &products[i].reorder_class);
                           printf("Current Class: %s\n", class_name(products[i].reorder_class));
                           printf("Enter new Class (1=Premium, 2=Trial, 3=Regular): ");
                           scanf("%d", &products[i].reorder_class);

                           save_product();

                          printf("\nProduct updated successfully!\n");
                           break;
                       }
                  }

                          if(found == 0)
                      {
                          printf("\nProduct ID not found!\n");
                        }
                   }                                     



                               void billing()
                         {
                               int id;
                               int buy_quantity;
                               int found;
                               float total = 0;

                              printf("\n===== BILLING =====\n");

                             while(1)
                         {
                             printf("\nEnter Product ID (0 to finish): ");
                              scanf("%d", &id);

                              if(id == 0)
                         {
                              break;
                            }

                             found = 0;

                             for(int i = 0; i < productcount; i++)
                           {
                             if(products[i].product_id == id)
                           {
                              found = 1;

                             printf("Product: %s\n", products[i].brand_name);
                             printf("Price: %.2f\n", products[i].price);
                              printf("Available Quantity: %d\n", products[i].quantity);

                             printf("Enter quantity to buy: ");
                             scanf("%d", &buy_quantity);

                            if(buy_quantity <= 0)
                         {
                            printf("Invalid quantity!\n");
                          }
                            else if(buy_quantity > products[i].quantity)
                        {
                             printf("Insufficient stock!\n");
                           }
                              else
                           {
                              float amount = products[i].price * buy_quantity;

                               total = total + amount;

                               products[i].quantity =
                               products[i].quantity - buy_quantity;
                               check_low_stock();

                                printf("Added to bill: %.2f\n", amount);
                                printf("Remaining Stock: %d\n",
                                products[i].quantity);
                           } 

                                  break;
                           }
                           }

                                if(found == 0)
                           {
                                printf("Product ID not found!\n");
                           }
                            } 

                                  if(total > 0)
                               {
                                   save_product();

                                 printf("\n================================\n");
                                 printf("           FINAL BILL\n");
                                 printf("================================\n");
                                 printf("Total Amount: %.2f\n", total);
                                 printf("================================\n");

                                 printf("Stock updated successfully!\n");
                                }
                                    else
                                 {
                                       printf("\nNo purchase made.\n");
                               }
                           } 



                           int get_threshold(int cls)      // below this = low stock
                      {
                              if(cls == 1) return 5;      // premium: low at 5
                              if(cls == 2) return 5;      // trial: low at 5
                              return 20;                  // regular: low at 20
                              }

                           int get_target(int cls)         // stock level we want after reorder
                      {
                              if(cls == 1) return 20;     // premium: keep small
                              if(cls == 2) return 15;     // trial: limited
                                 return 100;                 // regular: high volume
                          }

                        const char* class_name(int cls)
                      {
                            if(cls == 1) return "Premium (costly)";
                            if(cls == 2) return "New/Trial";
                             return "Regular (fast-moving)";
                          }
                          

                           void check_low_stock(void)
                         {
                               for(int i = 0; i < productcount; i++)
                           {
                               if(products[i].quantity < get_threshold(products[i].reorder_class))
                         {
                                printf("\n*** LOW STOCK ALERT! ***\n");
                                printf("Product: %s\n", products[i].brand_name);
                               printf("Current Stock: %d\n", products[i].quantity);
                          }
                              }
                                  }

                                  void low_stock_report(void)
                                  {
                                    int found =0;
                                    printf("\n===== LOW STOCK REPORT =====\n");
                                    printf("%-6s %-15s %-22s %-6s %-9s\n", "id", "brand", "class", "stock", "suggest");
                                  
                                  for(int i=0; i<productcount; i++)
                                  {
                                    int cls = products[i].reorder_class;

                                    if(products[i].quantity < get_threshold(cls))
                                    {

                                      int suggest =get_target(cls) - products[i].quantity;
                                      printf("%-6d %-15s %-22s %-6d %-9d\n",
                                              products[i].product_id,
                                              products[i].brand_name,
                                              class_name(cls),
                                              products[i].quantity,
                                              suggest);

                                      found = 1;
                                    
                                    }
                                  }
                                 
                                  
                                      if(!found)
                                     printf("All products have sufficient stock.\n");
                                  }

                                     void reorder_stock(void)
                              {
                                     int id, qty, found = 0;

                                     low_stock_report();

                                     printf("\nEnter Product ID to reorder (0 to cancel): ");
                                     scanf("%d", &id);
                                     if(id == 0) return;

                                    for(int i = 0; i < productcount; i++)
                                 {
                                    if(products[i].product_id == id)
                              {
                                    int cls = products[i].reorder_class;
                                    int suggest = get_target(cls) - products[i].quantity;
                                    if(suggest < 0) suggest = 0;

                                    found = 1;
                                    printf("\nProduct: %s  [%s]\n", products[i].brand_name, class_name(cls));
                                    printf("Current stock: %d\n", products[i].quantity);
                                    printf("Suggested order: %d (approx cost: %.2f)\n",
                                                             suggest, suggest * products[i].price);

                                   if(cls == 1)
                                   printf("Note: costly item - keep order limited.\n");
                                   else if(cls == 2)
                                   printf("Note: trial item - order limited until sales are proven.\n");

                                   printf("Enter quantity received/ordered (0 to skip): ");
                                   scanf("%d", &qty);

                                   if(qty > 0)
                            {
                                   products[i].quantity += qty;
                                   save_product();
                                   printf("Stock updated. New stock = %d\n", products[i].quantity);
                                }
                              
                                   else
                                   printf("No order placed.\n");
                                   break;
                                }
                             }

                                  if(!found)
                                  printf("Product ID not found!\n");
                            }
                                  
                                  
                          void add_dealer(void)
                      {
                             if(dealercount >= 100)
                   {
                             printf("Dealer storage is full!\n");
                             return;
                      }

                             printf("Enter Dealer ID: ");
                             scanf("%d", &dealers[dealercount].dealer_id);

                             printf("Enter Dealer Name: ");
                             scanf(" %49[^\n]", dealers[dealercount].dealer_name);

                             printf("Enter Contact Number: ");
                            scanf("%10s", dealers[dealercount].contact_number);

                             dealercount++;
                             save_dealer();

                            printf("Dealer added successfully!\n");
                         }
                         void save_dealer(void)
                      {
                               FILE *fp = fopen("dealers.dat", "wb");

                                 if(fp == NULL)
                        {
                                printf("Error saving dealer data!\n");
                                  return;
                              }

                                  fwrite(dealers, sizeof(struct dealer), dealercount, fp);
                                  fclose(fp);
                           }
                             void load_dealer(void)
                          {
                                FILE *fp = fopen("dealers.dat", "rb");
                                 if(fp == NULL)
                                 {
                                  dealercount = 0;
                                   return;
                                 }
                                 dealercount = (int)fread(dealers, sizeof(struct dealer), 100, fp);

                                  while(!feof(fp) && dealercount < 100)
                                  {
                                    if(fread(&dealers[dealercount], sizeof(struct dealer), 1, fp) == 1)
                                     dealercount++;

                                      else

                                     break;
                                }
                                fclose(fp);

                                  }



                            // ADD THESE FUNCTIONS HERE

                              void save_purchase(void)
                           {
                               FILE *fp = fopen("purchases.dat", "wb");

                               if(fp == NULL)
                            {
                              printf("Error saving purchase records!\n");
                              return;
                         }

                            fwrite(purchases, sizeof(struct purchase), purchasecount, fp);
                            fclose(fp);
                         }


                           void load_purchase(void)
                      {
                           FILE *fp = fopen("purchases.dat", "rb");

                           if(fp == NULL)
                        {
                           purchasecount = 0;
                          return;
                       }

                           purchasecount = (int)fread(purchases, sizeof(struct purchase), 500, fp);
                           fclose(fp);
                        }


                             // EXISTING FUNCTION CONTINUES

                        
                           

                         void view_dealers(void)
                         {


                           int i;

                          if(dealercount == 0)
                       {
                             printf("\nNo dealer available!\n");
                              return;
                          }

                             printf("\n========== DEALER DETAILS ==========\n");

                              for(i = 0; i < dealercount; i++)
                         {
                               printf("\nDealer ID: %d", dealers[i].dealer_id);
                                 printf("\nDealer Name: %s", dealers[i].dealer_name);
                                   printf("\nContact Number: %s\n", dealers[i].contact_number);
                         }
                        }  

                     void add_stock(void)   
                        
  {
    int pid, did, qty;
    int pindex = -1, dindex = -1;
    float price;
    char date[15];

    if(productcount == 0 || dealercount == 0)
    {
        printf("\nPlease add at least one product and one dealer first!\n");
        return;
    }

    if(purchasecount >= 500)
    {
        printf("\nPurchase record storage is full!\n");
        return;
    }

    printf("\n========== ADD STOCK / PURCHASE ENTRY ==========\n");

    view_products();

    printf("\nEnter Product ID: ");
    scanf("%d", &pid);

    for(int i = 0; i < productcount; i++)
    {
        if(products[i].product_id == pid)
        {
            pindex = i;
            break;
        }
    }

    if(pindex == -1)
    {
        printf("Product not found!\n");
        return;
    }

    view_dealers();

    printf("\nEnter Dealer ID: ");
    scanf("%d", &did);

    for(int i = 0; i < dealercount; i++)
    {
        if(dealers[i].dealer_id == did)
        {
            dindex = i;
            break;
        }
    }

    if(dindex == -1)
    {
        printf("Dealer not found!\n");
        return;
    }

    printf("\nProduct: %s\n", products[pindex].brand_name);
    printf("Dealer: %s\n", dealers[dindex].dealer_name);
    printf("Current Stock: %d\n", products[pindex].quantity);

    printf("\nEnter Quantity Purchased: ");
    scanf("%d", &qty);

    if(qty <= 0 || products[pindex].quantity > 2147483647 - qty)
    {
        printf("Invalid purchase quantity!\n");
        return;
    }

    printf("Enter Purchase Price Per Unit: ");
    scanf("%f", &price);

    if(price <= 0)
    {
        printf("Invalid purchase price!\n");
        return;
    }

    purchases[purchasecount].purchase_id = purchasecount + 1;
    purchases[purchasecount].product_id = pid;
    purchases[purchasecount].dealer_id = did;
    purchases[purchasecount].quantity = qty;
    purchases[purchasecount].purchase_price = price;
    purchases[purchasecount].total_amount = qty * price;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(date, sizeof(date), "%d-%m-%Y", t);

    strcpy(purchases[purchasecount].purchase_date, date);

    products[pindex].quantity += qty;

    strcpy(dealers[dindex].last_purchase_date, date);
    dealers[dindex].last_purchase_quantity = qty;
    dealers[dindex].last_payment = purchases[purchasecount].total_amount;

    purchasecount++;

    save_product();
    save_dealer();
    save_purchase();

    printf("\n========== PURCHASE SUCCESSFUL ==========\n");
    printf("Purchase ID: %d\n", purchases[purchasecount - 1].purchase_id);
    printf("Product: %s\n", products[pindex].brand_name);
    printf("Quantity Purchased: %d\n", qty);
    printf("Purchase Price: %.2f\n", price);
    printf("Total Amount: %.2f\n", purchases[purchasecount - 1].total_amount);
    printf("New Stock: %d\n", products[pindex].quantity);
    printf("Purchase Date: %s\n", date);
}

void view_purchase_history(void)
{
    if(purchasecount == 0)
    {
        printf("\nNo purchase records available!\n");
        return;
    }

    printf("\n================ PURCHASE HISTORY ================\n");

    printf("%-6s %-15s %-15s %-8s %-12s %-12s %-12s\n",
           "ID", "Product ID", "Dealer ID", "Qty",
           "Price/Unit", "Total", "Date");

    for(int i = 0; i < purchasecount; i++)
    {
        printf("%-6d %-15d %-15d %-8d %-12.2f %-12.2f %-12s\n",
               purchases[i].purchase_id,
               purchases[i].product_id,
               purchases[i].dealer_id,
               purchases[i].quantity,
               purchases[i].purchase_price,
               purchases[i].total_amount,
               purchases[i].purchase_date);
    }

    printf("\nTotal Purchase Transactions: %d\n", purchasecount);
}
                              
                    // PRODUCT MANAGEMENT MENU
                               void product_menu()
                          {
                               int choice;

                               while(1)
                            {
        printf("\n========== PRODUCT MANAGEMENT ==========\n");
        printf("1. Add New Product\n");
        printf("2. View All Products\n");
        printf("3. Update Product\n");
        printf("4. Delete Product\n");
        printf("0. Back to Main Menu\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: add_product(); break;
            case 2: view_products(); break;
            case 3: update_product(); break;
            case 4: delete_product(); break;
            case 0: return;
            default: printf("Invalid choice!\n");
        }
    }
}


// STOCK MANAGEMENT MENU
void stock_menu()
{
    int choice;

    while(1)
    {
        printf("\n========== STOCK MANAGEMENT ==========\n");
        printf("1. View Current Stock\n");
        printf("2. Low Stock Report\n");
        printf("3. Reorder Stock\n");
        printf("4. Add Stock / Purchase Entry\n");
        printf("5. View Purchase History\n");
        printf("0. Back to Main Menu\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: view_products(); 
                    break;
            case 2: low_stock_report(); 
                    break;
            case 3: reorder_stock(); 
                    break;
            case 4: add_stock();
                    break;
            case 5: view_purchase_history();
                    break;
            case 0: return;
            default: printf("Invalid choice!\n");
        }
    }
}


// DEALER MANAGEMENT MENU
void dealer_menu()
{
    int choice;

    while(1)
    {
        printf("\n========== DEALER MANAGEMENT ==========\n");
        printf("1. Add New Dealer\n");
        printf("2. View All Dealers\n");
        printf("0. Back to Main Menu\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: add_dealer(); break;
            case 2: view_dealers(); break;
            case 0: return;
            default: printf("Invalid choice!\n");
        }
    }
}


// SALES AND BILLING MENU
void sales_menu()
{
    int choice;

    while(1)
    {
        printf("\n========== SALES & BILLING ==========\n");
        printf("1. Generate Bill\n");
        printf("0. Back to Main Menu\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: billing(); break;
            case 0: return;
            default: printf("Invalid choice!\n");
        }
    }
}


// MAIN FUNCTION
int main()
{
    int choice;

    load_product();
    load_dealer();
    load_purchase();
    check_low_stock();

    if(login() != 1)
    {
        return 0;
    }

    printf("\nLogin successful!\n");

    while(1)
    {
        printf("\n");
        printf("============================================\n");
        printf("       GROCERY STORE MANAGEMENT SYSTEM\n");
        printf("============================================\n");

        printf("1. Product Management\n");
        printf("2. Stock Management\n");
        printf("3. Dealer Management\n");
        printf("4. Sales & Billing\n");
        printf("5. Exit\n");

        printf("============================================\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);

        switch(choice)
        {
            case 1: product_menu(); break;
            case 2: stock_menu(); break;
            case 3: dealer_menu(); break;
            case 4: sales_menu(); break;

            case 5:
                printf("\nThank you for using Grocery Store Management System!\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}