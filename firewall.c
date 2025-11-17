#include <stdio.h>
#include <string.h>
#include <stdbool.h>
typedef struct firewall_rules{

 char src_ip[30];
  char des_ip[30];
  int port;
 char protocol[20];
  bool check;

}firewall_rules;

typedef struct user_request{

 char src_ip[30];
  char des_ip[30];
  int port;
 char protocol[20];


}user_request;
user_request userRequest();
int match_requst(firewall_rules *allowd_request,user_request requst,int array_num);
int  main(int argc, char *argv[])
{

  firewall_rules allowd_request[]={
    {"ANY","ANY",20,"TCP",false},
    {"10.0.0.20", "8.8.8.8", 53, "UDP", false},
   {"172.16.5.4", "10.0.0.3", 22, "TCP", false},
  {"192.168.56.3", "1.1.1.1", 8080, "TCP", true},
    {"ANY", "203.0.113.99", 110, "TCP", true},
    {"ANY", "ANY", 80, "TCP", true}
  };
  int num_allowed_array = sizeof(allowd_request)/sizeof(firewall_rules);
    user_request request =   userRequest();
   int msg= match_requst(allowd_request,request,num_allowed_array);
  if (msg==1) {
    printf("Request granted \n");
  } else {
        printf("Request Denied \n");
  }
  return 0;
}
user_request userRequest(){

  user_request request;
  printf("Enter src ip: \n");
  scanf("%s",request.src_ip);
   printf("Enter dest ip: \n");
  scanf("%s",request.des_ip);
   printf("Enter port: \n");
  scanf("%d",&request.port);
   printf("Enter protocol: \n");
  scanf("%s",request.protocol);

  return request;
};
int  match_requst(firewall_rules *allowd_request,user_request requst, int array_num){
  

   if (requst.port==20 && strcmp(requst.protocol,"UDP")==0)
  {
     return 1;
  }

  else  if (requst.port==20 && strcmp(requst.protocol,"TCP")==0)
  {
     return 0;
  }
  else if (strcmp(requst.src_ip,"10.0.0.20")==0 && strcmp(requst.des_ip,"8.8.8.8")==0&& strcmp(requst.protocol,"TCP")==0 && requst.port==53){
       return 0;
  }else  if (requst.port=80 && strcmp(requst.protocol,"TCP")==0)
  {
     return 1;
  }

  for (int  i = 0; i < array_num; i++)
  {
    bool src_match = strcmp(requst.src_ip,allowd_request[i].src_ip)==0 || strcmp(allowd_request[i].src_ip,"ANY")==0;
     bool des_match = strcmp(requst.des_ip,allowd_request[i].des_ip)==0 || strcmp(allowd_request[i].des_ip,"ANY")==0;
     bool port_match;
       if(requst.port==allowd_request[i].port){
         port_match=true;
       }
       bool protocol_match = strcmp(requst.protocol,allowd_request[i].protocol)==0;
     bool check_match=false;
      if(allowd_request[i].check==true){
         check_match=true;
       }
    if (src_match==true && des_match==true && port_match==true && protocol_match==true && check_match==true) {

      return 1;
    }else {
      return 0;
    }
  }




};
