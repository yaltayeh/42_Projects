# Use a base image
FROM debian:latest

# Set working directory
WORKDIR /app

# Copy files into the image
COPY . /app

# Install dependencies
RUN apt-get update && apt-get install -y curl

# Define the command to run
CMD ["bash"]