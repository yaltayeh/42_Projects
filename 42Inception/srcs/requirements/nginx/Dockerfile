# Use a base image
FROM ubuntu:latest

# Install dependencies
RUN apt-get update 					\
	&& apt-get install nginx 	\
	&& rm -rf /var/lib/apt/lists/*

COPY nginx.conf /etc/nginx/nginx.conf
COPY conf.d /etc/nginx/conf.d
COPY certs /srv/www/ssl

EXPOSE 80 443

# Define the command to run
CMD ["nginx", "-g", "daemon off;"]