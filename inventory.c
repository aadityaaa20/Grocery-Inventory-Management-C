#include<stdio.h>
#include<string.h>
                   
  struct product{
    int product_id;
    char product_type[30];
    char brand_name[30];
    float price;
    char unit[10];
    char mfg_date[15];
    char exp_date[15];
    int quantity;
   };
                               struct product products[100];
                               int productcount=0;                     


                                  int login()
                                  {
                                  char username[30];
                                  char password[30];

                                    printf("enter username:");
                                    scanf("%s",username);

                                    printf("enter the password:");
                                    scanf("%s",password);


                              if (strcmp(username,"admin")==0 && strcmp(password,"1234")==0)
                                {
                                  printf("welcome user\n");
                                  return 1;
                                }
                              
                              else{
                                printf("invalid username or password\n");
                                return 0;
                              }
                              
                            }
                            void save_product();

                            void load_product(){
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

                                  printf("-----------------------------\n");
                           }
                       }


                               int main()
                      {
                              int choice;
                              load_product();

                              if(login()!=1)
                        {
                                  return 0;
                                                          }
                              printf("login successfully\n");
               
                              while(1){
                              printf("\n=====INVENTORY MANAGEMENT SYSTEM=====\n");
                              printf("1. Add Product\n");
                              printf("2. VIEW Products\n");
                              printf("3. Exit\n");
                              printf("Enter your choice: ");

                             scanf("%d",&choice);
            
          

                             switch(choice)
                             {
                    
                                  case 1:
                                          add_product(); 
                                          break;

                                  case 2:
                                          view_products();
                                           break;
                                   case 3:
                                          return 0;

                                   default: 
                 
                                             printf("Invalid choice!\n");
                                               break;


                                      }
 
                                 }
                                  }
               

