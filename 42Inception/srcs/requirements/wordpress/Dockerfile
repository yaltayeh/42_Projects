# Use a base image
FROM ubuntu:latest

RUN wget http://wordpress.org/latest.zip


EXPOSE 9000
ENTRYPOINT ["/entrypoint.sh"]
CMD ["php-fpm", "-F"]
