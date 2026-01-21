#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <string>
#include <iostream>

/* 
header is of 4 bytes and maxBytes can be stored as 512 bytes
header stores the body length that is the current body length
data stores the header+bodyLength with maximum size of header+maxBytes

client attempts to send message:- It will encode header and put message into the data and send data
server gets the message, decodes the header, get the bodylength from the header and hence complete body
then server sends the message to all the clients connected to that room.
*/


class Message {
    public: 
        Message() : bodyLength_(0) {}
        
        static constexpr std::size_t maxBytes = 512;
        static constexpr std::size_t header = 4;

        Message(std::string message){
            bodyLength_ = getNewBodyLength(message.size());
            encodeHeader();
            std::memcpy(data + header, message.c_str(), bodyLength_);
        };

        void printMessage(){
            std::string message = getData();
            std::cout<<"Message recieved: "<<message<<std::endl;
        }

        std::string getData(){
            const std::size_t length = header + bodyLength_;
            std::string result(data, length);
            return result;
        }

        std::string getBody(){
            std::string dataStr = getData();
            std::string result = dataStr.substr(header, bodyLength_);
            return result;
        }

        size_t getNewBodyLength(size_t newLength){
            if(newLength > maxBytes){
                return maxBytes;
            }
            return newLength;
        }

        void encodeHeader(){
            char new_header[header+1] = "";
            std::snprintf(new_header, sizeof(new_header), "%4d", static_cast<int>(bodyLength_));
            std::memcpy(data, new_header, header);
        }
        
       bool decodeHeader(){
            char new_header[header+1] = "";
            std::strncpy(new_header, data, header);
            new_header[header] = '\0';
            int headerValue = std::atoi(new_header);
            if(headerValue > static_cast<int>(maxBytes)){
                bodyLength_ = 0;
                return false;
            }
            bodyLength_ = static_cast<std::size_t>(headerValue);
            return true;
        }

        size_t getBodyLength(){
            return bodyLength_;
        }

    private: 
        char data[header+maxBytes] {};
        size_t bodyLength_;
};

#endif // MESSAGE_HPP
